/* 
 * File:   vgm.h
 * Author: zackerthescar
 *
 */

#ifndef VGM_H
#define	VGM_H

extern "C" {
#include "spi.h"
#include "pff.h"
#include <avr/io.h>
#define F_CPU 20000000
#include <util/delay.h>
}

#include "ardshim.h"
#include "opl3duo.h"

// fuck it
extern FATFS fs;

enum playbackStatus{
  PLAYBACK_PLAYING = 1,
  PLAYBACK_COMPLETE = 2,
  PLAYBACK_ERROR_UNSUPPORTED_CODE = 3,
  PLAYBACK_ERROR_SD_INIT_FAILURE = 4,
  PLAYBACK_ERROR_FILE_OPEN_FAILURE = 5,
  PLAYBACK_ERROR_INVALID_FILE_TYPE = 6,
  PLAYBACK_PAUSED = 7,
};

const uint32_t SAMPLES_PER_SECOND = 44100;
const uint8_t OFFSET_SAMPLE_COUNT = 0x18;
const uint8_t OFFSET_LOOP_OFFSET = 0x1C;
const uint8_t OFFSET_VGM_DATA_OFFSET = 0x34;

const uint8_t CODE_CHIP_YMF262_0 = 0x5E;
const uint8_t CODE_CHIP_YMF262_1 = 0x5F;
const uint8_t CODE_WAIT_N_SAMPLES = 0x61;
const uint8_t CODE_WAIT_735_SAMPLES = 0x62;
const uint8_t CODE_WAIT_882_SAMPLES = 0x63;
const uint8_t CODE_END_OF_DATA = 0x66;
const uint8_t CODE_WAIT_1_SAMPLE = 0x70;
const uint8_t CODE_WAIT_16_SAMPLES = 0x7F;

void error_code(enum playbackStatus);
void vgm_init(OPL3*);
void load_vgm_song(char *filename);
void loop();
void unsupported_code();
void play_song();



#endif	/* VGM_H */

