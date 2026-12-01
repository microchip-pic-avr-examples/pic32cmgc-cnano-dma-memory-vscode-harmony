/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include <string.h>                     // Defines strncmp
#include <stdio.h>
#include "definitions.h"                // SYS function prototypes

/* Macro definitions */
#define LED_On      LED0_Set
#define LED_Off     LED0_Clear

#define TRANSFER_SIZE 1024

char srcBuffer[TRANSFER_SIZE] = {};
char dstBuffer1[TRANSFER_SIZE] = {};
char dstBuffer2[TRANSFER_SIZE] = {};
volatile bool completeStatus = false;
static volatile bool errorStatus = false;
volatile uint8_t transfersDone = 0;
volatile uint32_t timeStamp = 0;
uint32_t transferCyclesBeatSize32 = 0, transferCyclesBeatSize16 = 0;

void DMA_Callback(DMAC_TRANSFER_EVENT status, uintptr_t context) {
    timeStamp = timeStamp - SYSTICK_TimerCounterGet();
    if (status == DMAC_TRANSFER_EVENT_COMPLETE) {
        completeStatus = true;
    } else {
        errorStatus = true;
        transfersDone--;
    }
}

void SW0_callback() {
    transfersDone++;
}
// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

int main(void) {
    uint32_t i = 0;
    uint32_t channelSettings32Bit = 0;

    /* Initialize all modules */
    SYS_Initialize(NULL);
    EIC_CallbackRegister(EIC_PIN_3, SW0_callback, 0);
    LED_Off();

    /* Build the srcBuffer */
    while (i < TRANSFER_SIZE) {
        srcBuffer[i] = (uint8_t) i;
        i++;
    }
    printf("\n\r-----------------------------------------------------------------");
    printf("\n\r\t\t    DMAC Memory Transfer DEMO\t\t\t");
    printf("\n\r-----------------------------------------------------------------");

    printf("\n\r Press SW0 once to initiate a data transfer with 16-bit Beat size.");
    printf("\n\r Press it again to initiate a data transfer with 32-bit Beat size.");
    printf("\n\r Press it again to validate the data transferred.");
    printf("\n\r-----------------------------------------------------------------");
    printf("\n\r");

    /* Register a callback with DMAC PLIB to get transfer complete and error
     * events. */
    DMAC_ChannelCallbackRegister(DMAC_CHANNEL_0, DMA_Callback, 0);
    //channelSettings16Bit = DMAC_ChannelSettingsGet(DMAC_CHANNEL_0);

    while (transfersDone < 4) {
        switch (transfersDone) {
            case 1:
            {
                if (completeStatus == false) {
                    SYSTICK_TimerStart();
                    timeStamp = SYSTICK_TimerCounterGet();
                    DMAC_ChannelTransfer(DMAC_CHANNEL_0, &srcBuffer, &dstBuffer1, TRANSFER_SIZE);
                    while (completeStatus == false);
                    transferCyclesBeatSize16 = timeStamp;
                    printf("\n\r Number of Transfer Cycles with Beat Size 16 --> %lu", transferCyclesBeatSize16);
                }
                break;
            }
            case 2:
            {
                if (completeStatus == true) {
                    completeStatus = false;
                    channelSettings32Bit = DMAC_ChannelSettingsGet(DMAC_CHANNEL_0);
                    channelSettings32Bit = (channelSettings32Bit & ~DMAC_BTCTRL_BEATSIZE_Msk) | DMAC_BTCTRL_BEATSIZE(DMAC_BTCTRL_BEATSIZE_WORD_Val);
                    DMAC_ChannelSettingsSet(DMAC_CHANNEL_0, channelSettings32Bit);
                    SYSTICK_TimerStart();
                    timeStamp = SYSTICK_TimerCounterGet();
                    DMAC_ChannelTransfer(DMAC_CHANNEL_0, &srcBuffer, &dstBuffer2, TRANSFER_SIZE);
                    while (completeStatus == false);
                    transferCyclesBeatSize32 = timeStamp;
                    completeStatus = false;
                    printf("\n\r Number of Transfer Cycles with Beat Size 32 --> %lu", transferCyclesBeatSize32);
                }
                break;
            }
            case 3:
            {
                if ((strncmp(srcBuffer, dstBuffer1, TRANSFER_SIZE) == 0) && (strncmp(srcBuffer, dstBuffer2, TRANSFER_SIZE) == 0)) {
                    /* Successfully transferred the data using DMAC */
                    printf("\n\r");
                    printf("\n\r DMAC Memory Transfer Successful with Data Match\n\r");
                }
                else {
                    /* Data transfers done, but data mismatch occurred */
                    printf("\n\r");
                    printf("\n\r DMAC Memory Transfer Successful with Data Mismatch !!!\n\r");
                }
                transfersDone++;
                break;
            }
            default:
            {
                break;
            }
        }
    }
    LED_On();
    printf("\n\r-----------------------------------------------------------------");
    while (true) {
        ;
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE);
}

/*******************************************************************************
 End of File
*/

