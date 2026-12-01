<!-- Please do not change this html logo with link -->
<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Memory Data Transfer Using the Direct Memory Access Controller (DMAC) for PIC32CM GC Devices

This example project uses the PIC32CM GC00 Curiosity Nano board to show how to configure the DMAC to perform a data transfer from a source memory location to a destination memory data location. Pressing SW0 once will start a 16-bit beat transfer and display the measured transfer cycle time in the terminal. Pressing it again will start a 32-bit beat transfer, again displaying the transfer cycle time. Pressing SW0 for the third time will trigger a validation where the data in the source memory location is compared to the data in the destination memory locations. If the data matches, the validation is successful and a message is again displayed in the terminal. After the data validation, LED0 is turned on and the program stops.

## Related Documentation

- [PIC32CM GC Product Page](https://www.microchip.com/en-us/products/microcontrollers/32-bit-mcus/pic32-sam/pic32cm-gc?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cmgc-cnano-dma-memory-vscode-harmony-github&utm_bu=MCU08)

## Software Used

- [Visual Studio Code® (VS Code®) v1.142](https://code.visualstudio.com/Download) or newer
- [MPLAB® Tools for VS Code® Extension Pack v1.2.8](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cmgc-cnano-dma-memory-vscode-harmony-github&utm_bu=MCU08) or newer
- [MPLAB® Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cmgc-cnano-dma-memory-vscode-harmony-github&utm_bu=MCU08)
- [MPLAB® XC32 v6.00](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc32?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cmgc-cnano-dma-memory-vscode-harmony-github&utm_bu=MCU08) or newer
- [Microchip PIC32CM-GC00 Series Device Support v1.0.27](https://packs.download.microchip.com/#collapse-Microchip-PIC32CM-GC00-DFP-pdsc) or newer

## Hardware Used

- [PIC32CM GC00 Curiosity Nano + Touch Evaluation Kit](https://www.microchip.com/en-us/development-tool/ev23z30a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC32CM-GC00&utm_content=pic32cmgc-cnano-dma-memory-vscode-harmony-github&utm_bu=MCU08)

   <img src="images/EV23Z30A.png" alt="Curiosity Nano Development Board" width="400">

- USB Type-C® cable

## Operation

### DMA Overview

The DMAC facilitates data transfers without intervention from the CPU. This peripheral helps to maximize system efficiency by enabling higher data transfer rates and freeing up the CPU time by using multiple dedicated hardware channels to directly move data from one memory location to another, or to a peripheral, and even from one peripheral to another. This is especially helpful for time- and resource-sensitive operations required in communications and analog applications.

When data is transferred by the DMA, they are called transactions. Transactions can be split into smaller data transfers. A Beat Transfer is the unit of data that can be accessed by the DMAC for transfer. The size of each beat unit can be configured to be 8-bit, 16-bit, or 32-bit. A Block Transfer is the amount of data that can be transferred by the DMAC without releasing the data bus and its size can range from 1k to 64k beats. A transaction can consist of multiple linked block transfers until the data transfer is completed.

In this example, the application will copy data stored in a source buffer to a destination buffer first by using a 16-bit beat size. The DMAC is then reconfigured to use a 32-bit beat size and the same operation is performed to see the performance difference.

### Performing Memory to Memory Data Transfers

Performing data transfers through the DMAC starts with configuring the DMA channel parameters before the DMAC peripheral is even enabled. Using the DMA Configurator of MCC Harmony, the following parameters can be configured:

- The DMA channel to be used 
- The trigger for a data transfer to begin
- The action to perform when a trigger is received, whether to transfer a beat of data, a block of data, or complete a whole transaction
- Whether the source and destination memory addresses are automatically incremented after every transfer
- The size of each access of the data bus i.e., the size of each beat unit indicated by the Beat Size bits (`BTCTRL.BEATSIZE`)

For this example, the DMA configuration is seen [here](#dma-configuration).

Once the DMAC channel is configured as shown above, a data transfer is triggered through the software by calling the `DMAC_ChannelTransfer` function. This function takes the channel number, the memory addresses of the source and destination buffers, and the total size of the data to be transferred in bytes and initiates a data transfer. An interrupt may be enabled to signal the completion of a data transfer. Once a transfer is completed, a simple check to see if the transfer was successful is to compare the data between the source and destination buffers. A match indicates that all the data has been copied correctly. 

**Figure 1.** DMAC Memory Data Transfer Flowchart

![DMAC Operation Flowchart](images/DMACMemoryFlow.png)

## Running the Example Project

1. Connect the USB Type-C Debugger Connector of the PIC32CM GC00 Curiosity Nano board to a PC using a USB Type-C cable.
2. If they are not already in the system, download and install the latest version of VS Code and the MPLAB Tools for VS Code extension.
3. If it is not already in the system, download and install the XC32 C-Compiler v6.00 or newer.
4. Clone or download this project from GitHub to your local machine.
5. If downloaded as a `.zip` file, extract the files to a location as close as possible to the root directory (e.g., C:/) before moving to the next step.
6. In VS Code, go to _File>Open Folder_. Navigate to the location where the project was extracted and select the `pic32cmgc-cnano-dma-memory-vscode-harmony` folder. Click the **Select folder** button to open the project. The MPLAB extension will automatically detect it as an MPLAB project.

    **Figure 2.** Opening the VS Code® Project

    ![Open Project Window](images/OpenProject.png)

7. Press CTRL+Shift+P to open the command palette. Type "MPLAB CMake: Clean and build" and select it. Choose the default configuration for building the project.

   **Figure 3.** Clean and Build Command

   ![Clean and Build](images/CleanAndBuild.png)

   Wait for the build to finish. Verify that the terminal displays the message "CMake Build successful. (exit code 0)".

   **Figure 4.** Build Successful

   ![Build Successful](images/BuildSuccessful.png)

8. Press CTRL+Shift+P again. Type "MPLAB: Program device" and select it.

   **Figure 5.** Program Device Command

   ![Program Device](images/ProgramDevice.png)

9. Verify that the program is running (see Figure 6).

    **Figure 6.** Program Complete

    ![Program Complete](images/ProgrammingComplete.png)

10. To view the output, launch MPLAB Data Visualizer by pressing CTRL+Shift+P and typing `MPLAB: Data Visualizer` in the VS Code command palette.

11. In MPLAB Data Visualizer, find the serial COM port for the PIC32CM GC00 Curiosity Nano board. It is listed under the PIC32CM GC00 Curiosity Nano + Touch dropdown, as shown in the figure below. Click the gear icon to check that the serial port settings match the SERCOM USART settings from the [SERCOM USART Configuration](#sercom-usart-configuration) section. Click the **Display as text in the terminal** button to view the terminal output. It will show the demo banner and the instructions for the demo.

    **Figure 7.** Location of Display as Text Button

    ![Display as text button](images/DisplayTerminal.png)

    **Figure 8.** Initial State While Waiting for Button Press

    ![Initial state](images/DMAInit.png)

12. Follow the application instructions to view the transfer cycle times for each DMA configuration and the result of the data transfer validation. After that, LED0 will light up and the program will stop. To run the demo again, program the device again (see Step 8).

    **Figure 9.** Final State of Demo

    ![Final State](images/DMAFinal.png)

    **Note:** Cycle time results may slightly vary due to oscillator differences.

13. <a id="mplab-kit-information"></a>*(Optional)* To look up the details behind the settings used in this example, such as pin assignments and clock configuration, open the **MPLAB: Kit Information** tab by selecting the PIC32CM GC00 Curiosity Nano + Touch kit in the MPLAB view of the VS Code side bar.

    **Figure 10.** MPLAB® Tools

    ![Kit Information](images/KitViewer.png)

    **Figure 11.** MPLAB® Kit Information

    <img src="images/KitViewerTab.png" alt="Kit Information" width="600">

## MPLAB® Code Configurator (MCC) Project Configuration

This example project is preconfigured to work out of the box. To view or verify the configuration of the individual components of the application, the example project can be opened by launching MCC and opening the MCC configuration.

**Figure 12.** Project Components

![Project graph](images/ProjectGraph.png)

<a name="dma-configuration"></a>

### DMA Configuration

Open the DMA Configurator tool from the Plugins section in the **Project Graph** tab to verify that the DMA is configured as below. 

**Figure 13.** DMA Configuration

![DMA Configuration](images/DMASettings.png)

<a name="sercom-usart-configuration"></a>

### SERCOM USART Configuration

In the **Project Graph** tab, click the SERCOM2 block to open the SERCOM2 USART Configuration window and verify that the SERCOM is configured as below.

**Figure 14.** SERCOM USART Configuration

![SERCOM USART Configuration](images/SERCOMConfig.png)
 
### SysTick Configuration

Click the System block in the **Project Graph** tab to enable SysTick.

**Figure 15.** SysTick Configuration

![SysTick Enable](images/Systick.png)

### External Interrupt Configuration

Click the EIC block in the **Project Graph** tab to view how SW0 is configured.

**Figure 16.** EIC Configuration

![EIC Enable](images/EICConfig_1.png)

### Pin Configuration

Open the Pin Configurator tool from the Plugins section in the **Project Graph** tab to verify that the following pins are configured as expected in the Pin Settings table.

**Table 1.** PIC32CM GC00 Curiosity Nano Board Pin Configuration

| Pin Number | Pin ID | Custom Name | Function         | Direction | Latch | Pull Up  |
| ---------- | ------ | ----------- | ---------------- | --------- | ----- | -------- |
| 28         | PC03   | SW0         | EIC_EXTINT3      | N/A       | N/A   | Enabled  |
| 29         | PC04   | USART_TX    | SERCOM2_PAD0     | N/A       | N/A   | Disabled |
| 44         | PD07   | LED0        | GPIO             | Out       | Low   | Disabled |

For the pin allocations of the board, refer to the Kit Pinout Viewer or the [Kit User Guide](https://ww1.microchip.com/downloads/aemDocuments/documents/DEV/ProductDocuments/UserGuides/PIC32CM-GC00-Curiosity-Nano-Touch-DS50004123.pdf), both of which can be opened from the **MPLAB: Kit Information** tab (see [Step 13](#mplab-kit-information)).

## Application Source Code

The application source code is located in the `main.c` file.

### Include Headers and Global Variables

```c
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
```

### `Main()`Application Code

```c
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
```

### DMA Interrupt Handler Code

```c
void DMA_Callback(DMAC_TRANSFER_EVENT status, uintptr_t context) {
    timeStamp = timeStamp - SYSTICK_TimerCounterGet();
    if (status == DMAC_TRANSFER_EVENT_COMPLETE) {
        completeStatus = true;
    } else {
        errorStatus = true;
        transfersDone--;
    }
}
```

### Switch Interrupt Handler Code

```c
void SW0_callback() {
    transfersDone++;
}
```

## Conclusion

The DMAC peripheral optimizes system performance by directly moving data between memory locations without CPU intervention. The flexibility and ease of configuring the peripheral with MCC Harmony make it a handy tool in making sure any program runs as smoothly and as efficiently as possible in the least amount of time.

## Related Projects

For more ways to use the DMAC peripheral, check out the other DMAC example projects:
- [Peripheral to Memory Data Transfer Using the Direct Memory Access Controller (DMAC) for PIC32CM GC Devices](https://github.com/microchip-pic-avr-examples/pic32cmgc-cnano-dma-usart-vscode-harmony.git)
- [Data Integrity Validation Using the CRC Engine of the Direct Memory Access Controller (DMAC) for PIC32CM GC Devices](https://github.com/microchip-pic-avr-examples/pic32cmgc-cnano-dma-crc-vscode-harmony.git)