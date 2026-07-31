/* 
 * File:   spi.c
 * Author: zackerthescar
 *
 */

#include "spi.h"

// It turns out that SPI polling makes more sense in this context...
void SPI_init(void) {
    PORTA.DIR |= PIN4_bm; /* MOSI Output */
    PORTA.DIR &= ~PIN5_bm; /* MISO Input */
    PORTA.DIR |= PIN6_bm; /* SCLK Output */
    /* SPI.h does not, and will not, manage CS pins. */
    /* Shut down SPI bus if enabled */
    SPI0.CTRLA &= ~(SPI_ENABLE_bm);
    /* SPI0 parameters - SPI Master, 20 / 4 * 2 for 10MHz operation */
    SPI0.CTRLA = SPI_ENABLE_bm | SPI_MASTER_bm | SPI_PRESC_DIV4_gc | SPI_CLK2X_bm;
    /* SPI0 parameters - Always-Master, Buffer Mode*/
    SPI0.CTRLB = SPI_BUFEN_bm | SPI_SSD_bm;
    /* SPI0 interrupt parameters - TX, RX interrupts only*/
    // SPI0.INTCTRL =  SPI_RXCIE_bm | SPI_TXCIE_bm | SPI_IE_bm;
}

void SPI_init_400khz(void) {
    PORTA.DIR |= PIN4_bm; /* MOSI Output */
    PORTA.DIR &= ~PIN5_bm; /* MISO Input */
    PORTA.DIR |= PIN6_bm; /* SCLK Output */
    /* SPI.h does not, and will not, manage CS pins. */
    /* Shut down SPI bus if enabled */
    SPI0.CTRLA &= ~(SPI_ENABLE_bm);
    /* SPI0 parameters - SPI Master, 20 / 128 for 312.5KHz operation */
    SPI0.CTRLA = SPI_ENABLE_bm | SPI_MASTER_bm | SPI_PRESC_DIV128_gc;
    /* SPI0 parameters - Always-Master, Buffer Mode*/
    SPI0.CTRLB = SPI_BUFEN_bm | SPI_SSD_bm;
    /* SPI0 interrupt parameters - TX, RX interrupts only*/
    // SPI0.INTCTRL =  SPI_RXCIE_bm | SPI_TXCIE_bm | SPI_IE_bm;
}

void SPI_send(uint8_t data) {
    SPI_xchg(data);
}

uint8_t SPI_xchg(uint8_t data) {
    SPI0.DATA = data;

    while (!(SPI0.INTFLAGS & SPI_IF_bm))  /* waits until data is exchanged*/
    {
        ;
    }

    return SPI0.DATA;
}