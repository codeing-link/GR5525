/**
 *****************************************************************************************
 *
 * @file main.c
 *
 * @brief main function Implementation.
 *
 *****************************************************************************************
 * @attention
  #####Copyright (c) 2019 GOODIX
  All rights reserved.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are met:
  * Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.
  * Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.
  * Neither the name of GOODIX nor the names of its contributors may be used
    to endorse or promote products derived from this software without
    specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
  ARE DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDERS AND CONTRIBUTORS BE
  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
  POSSIBILITY OF SUCH DAMAGE.
 *****************************************************************************************
 */

/*
 * INCLUDE FILES
 *****************************************************************************************
 */
#include <stdio.h>
#include <string.h>
#include "app_log.h"
#include "app_io.h"
#include "app_gpiote.h"
#include "board_SK.h"

/*
 * DEFINES
 *****************************************************************************************
 */
#define LED1_PIN                 APP_IO_PIN_4      /* MSIO4 */
#define LED1_TYPE                APP_IO_TYPE_MSIO

#define LED2_PIN                 APP_IO_PIN_5      /* MSIO5 */
#define LED2_TYPE                APP_IO_TYPE_MSIO

/*
 * GLOBAL FUNCTION DEFINITIONS
 ****************************************************************************************
 */
void led_blink_init(void)
{
    uint16_t ret;
    app_io_init_t io_init = APP_IO_DEFAULT_CONFIG;

    /* Initialize LED1 on MSIO4 */
    io_init.pull = APP_IO_NOPULL;
    io_init.mode = APP_IO_MODE_OUTPUT;
    io_init.pin  = LED1_PIN;
    io_init.mux  = APP_IO_MUX;
    ret = app_io_init(LED1_TYPE, &io_init);
    if (ret != APP_DRV_SUCCESS)
    {
        printf("LED1 (MSIO4) init failed.\r\n");
    }
    else
    {
        printf("LED1 (MSIO4) init success.\r\n");
    }

    /* Initialize LED2 on MSIO5 */
    io_init.pull = APP_IO_NOPULL;
    io_init.mode = APP_IO_MODE_OUTPUT;
    io_init.pin  = LED2_PIN;
    io_init.mux  = APP_IO_MUX;
    ret = app_io_init(LED2_TYPE, &io_init);
    if (ret != APP_DRV_SUCCESS)
    {
        printf("LED2 (MSIO5) init failed.\r\n");
    }
    else
    {
        printf("LED2 (MSIO5) init success.\r\n");
    }

    /* Turn off both LEDs initially */
    app_io_write_pin(LED1_TYPE, LED1_PIN, APP_IO_PIN_RESET);
    app_io_write_pin(LED2_TYPE, LED2_PIN, APP_IO_PIN_RESET);
}

int main(void)
{
    board_init();

    printf("\r\n");
    printf("************************************************************\r\n");
    printf("*                LED Blink Example                         *\r\n");
    printf("*                                                          *\r\n");
    printf("*           LED1  ----->   MSIO4                           *\r\n");
    printf("*           LED2  ----->   MSIO5                           *\r\n");
    printf("*                                                          *\r\n");
    printf("*  Both LEDs will blink with 1 second interval.            *\r\n");
    printf("************************************************************\r\n");

    led_blink_init();

    printf("\r\nStarting LED blink...\r\n");

    while(1)
    {
        /* Turn on both LEDs */
        app_io_write_pin(LED1_TYPE, LED1_PIN, APP_IO_PIN_SET);
        app_io_write_pin(LED2_TYPE, LED2_PIN, APP_IO_PIN_SET);
        printf("LEDs ON\r\n");
        delay_ms(1000);

        /* Turn off both LEDs */
        app_io_write_pin(LED1_TYPE, LED1_PIN, APP_IO_PIN_RESET);
        app_io_write_pin(LED2_TYPE, LED2_PIN, APP_IO_PIN_RESET);
        printf("LEDs OFF\r\n");
        delay_ms(1000);
    }
}
