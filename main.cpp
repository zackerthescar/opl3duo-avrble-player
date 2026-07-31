#define F_CPU 20000000

extern "C" {
    #include <avr/cpufunc.h>
    #include <avr/io.h>
    #include <avr/interrupt.h>
    #include <util/delay.h>
    #include <stdbool.h>
    #include "spi.h"
    #include "diskio.h"
    #include "pff.h"
    #include "twi.h"
}

/* We are still mainly a C program here, we're only in C++ for
 * compatibility with Arduino code. */

#include "opl3duo.h"
#include "midi_instruments_4op.h"
#include "vgm.h"

FATFS fs;

char *songs[] = {
    "e1m1.vgm",
    "e1m3.vgm",
    "e3m1.vgm",
    "grabbag.vgm",
    "hero.vgm",
    "medium.vgm",
    "storm.vgm",
    "zelda.vgm",
    "demo.vgm",
    "eva.vgm",
    "megalov.vgm"
};

uint8_t song_index = 10;

extern volatile enum playbackStatus PlaybackStatus;

void init_sd_card(void)
{
	DSTATUS status;
	FRESULT result;

	/* Initialize physical drive */
	do {
		status = disk_initialize();
	} while (status != 0);

	/* Mount volume */
	result = pf_mount(&fs);
	if (result != FR_OK) {
        PORTF.OUT |= PIN5_bm;
    } else {
        PORTF.OUT &= ~(PIN5_bm);
    }
}

void forever_descending(OPL3& opl3d) {
    opl3d.setOPL3Enabled(true);
    opl3d.setAll4OPChannelsEnabled(true);
    Instrument4OP piano = opl3d.loadInstrument4OP(INSTRUMENT_PIANO3);
    opl3d.setInstrument4OP(0, piano);
	opl3d.setSynthMode(0, true);
    // Test descending scale
    while(1) {   
        for (int8_t i = 12; i > -1; i--) {
            if (i == 1 || i == 3 || i == 6 || i == 8 || i == 10) {
                continue;
            }
            opl3d.setPanning(0, true, true);
            opl3d.playNote(0, (i == 12) ? 6 : 5, (i == 12) ? 0 : i);
            _delay_ms(200);
            opl3d.setKeyOn(0, false);
            _delay_ms(300);
        }
        _delay_ms(800);
    }
}

int main() {
    /* Disable the main prescaler, CPU clock at full 20MHz */
    ccp_write_io((uint8_t *) &CLKCTRL.MCLKCTRLB, 0x00);
    PORTF.OUT &= ~(PIN3_bm);
    init_twi();
    TWI_sendByte(0x71, 0x76);
    uint8_t buf[4] = {6, 9, 6, 9};
    TWI_sendBytes(0x71, buf, 4);
    PORTF.DIR |= PIN5_bm;
    PORTF.OUT &= ~(PIN5_bm);
    /* Set all SPI latches to high, avoid conflicts! */
    PORTD.DIR |= PIN5_bm;
    PORTD.OUT |= PIN5_bm;
    PORTA.DIR |= PIN7_bm;
    PORTA.OUT |= PIN7_bm;
    init_sd_card();
    SPI_init();
    OPL3Duo opl3d;
    opl3d.begin();
    vgm_init(&opl3d);
    load_vgm_song(songs[song_index]);
    loop();
    while(1) {
        ;
    }

}