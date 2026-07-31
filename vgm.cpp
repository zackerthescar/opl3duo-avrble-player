#include "vgm.h"

OPL3 *opl3p;
uint32_t relativeLoopOffset;
volatile uint16_t waitSamples;
volatile enum playbackStatus PlaybackStatus = PLAYBACK_PLAYING;

#define BUFFER_SIZE 256

uint8_t buf[BUFFER_SIZE];
uint16_t c = 0, e = BUFFER_SIZE;

void error_code(enum playbackStatus e) {
    PlaybackStatus = e;
    while(1) {
        PORTA.OUTTGL |= PIN5_bm;
        _delay_ms(1000);
    }
}

void vgm_init(OPL3 *opl3_addr) {
    c = 0; e = BUFFER_SIZE;
    opl3p = opl3_addr;
    PlaybackStatus = PLAYBACK_PLAYING;
}

void load_buffer() {
    c = 0;
    pf_read(buf, BUFFER_SIZE, &e);
}

void load_vgm_song(char *filename) {
    if (pf_open(filename)) {
        error_code(PLAYBACK_ERROR_FILE_OPEN_FAILURE);
    }
    const uint8_t to_test[] = "Vgm ";
    uint8_t buf[4] = {0};
    uint16_t n = 0; // why is this 16 bits?
    pf_read(buf, 4, &n);
    if (n != 4) {
        error_code(PLAYBACK_ERROR_FILE_OPEN_FAILURE);
    }
    for (int i = 0; i < 4; ++i) {
        if (buf[i] != to_test[i]) {
            error_code(PLAYBACK_ERROR_FILE_OPEN_FAILURE);
        }
    }
    // At this point we get a bit more lax about the reading...
    pf_lseek(OFFSET_LOOP_OFFSET); // Get loop offset
    pf_read(buf, 4, &n);
    memcpy(&relativeLoopOffset, buf, 4);
    uint32_t relativeVgmOffset = 0;
    pf_lseek(OFFSET_VGM_DATA_OFFSET); // Get to where data starts
    pf_read(buf, 4, &n);
    memcpy(&relativeVgmOffset, buf, 4);
    pf_lseek(OFFSET_VGM_DATA_OFFSET + relativeVgmOffset);
    load_buffer();
}

void unsupported_code() {
    error_code(PLAYBACK_ERROR_UNSUPPORTED_CODE);
}

volatile void delay(uint16_t ms) {
    while(ms--) {
        _delay_ms(1);
    }
}

void loop() {

    while (PlaybackStatus == PLAYBACK_PLAYING) {
        if (c + 4 > e) {
            pf_lseek(fs.fptr - e + c);
            load_buffer();
        }
        play_song();
            // Play until finished/error
        if (waitSamples) {
        // This is what the VGM code called for... :(
        const double samples_per_mil = (double) SAMPLES_PER_SECOND / 1000;
        uint16_t wait_ms = (uint16_t) ((double)waitSamples/samples_per_mil);
        delay(wait_ms);
        waitSamples = 0;
        }
    }

}

void play_song() {
    uint8_t code = buf[c];
    switch (code) {
        case CODE_CHIP_YMF262_0:
            opl3p->write(0, buf[c + 1], buf[c + 2]);
            c += 3;
            break;
        case CODE_CHIP_YMF262_1:
            opl3p->write(1, buf[c + 1], buf[c + 2]);
            c += 3;
            break;
        case CODE_WAIT_N_SAMPLES:
            waitSamples = ((uint16_t) buf[c+1]) | ((uint16_t) buf[c+2] << 8);
            c += 3; 
            break;
        case CODE_WAIT_735_SAMPLES:
            waitSamples = 735;
            c += 1;
            break;
        case CODE_WAIT_882_SAMPLES:
            waitSamples = 882;
            c += 1;
            break;
        case CODE_END_OF_DATA:
            if (relativeLoopOffset) {
                pf_lseek(OFFSET_LOOP_OFFSET + relativeLoopOffset);
                load_buffer();
            } else {
                PlaybackStatus = PLAYBACK_COMPLETE;
            }
            break;
        case CODE_WAIT_1_SAMPLE ... CODE_WAIT_16_SAMPLES:
            waitSamples = code - CODE_WAIT_1_SAMPLE + 1;
            c += 1;
            break;
        default:
            unsupported_code(); // Handle unsupported VGM command
            break;
    }
}
