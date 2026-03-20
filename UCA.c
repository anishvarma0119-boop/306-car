/*
 * UCA.c
 *
 *  Created on: Oct 29, 2024
 *      Author: anish
 */
#include  "msp430.h"
#include  <string.h>
#include  "functions.h"
#include  "LCD.h"
#include  "ports.h"
#include "macros.h"
#include "movement.h"
#include "timers.h"
#include "adc.h"
#include "switches.h"
#define BEGINNING (0)
#define COMMAND_CHAR ('^')
#define COMMAND_FAST   ('F')
#define COMMAND_SLOW   ('S')
 char IOT_Ring_Rx[11];
 int iot_rx_wr;
 char iot_TX_buf[11];
unsigned int iot_tx;
unsigned int direct_iot;
 char USB_Ring_Rx[11];
unsigned int usb_rx_wr;
unsigned int temp;
unsigned int trans_enable;
char bleh[11];
unsigned int command_mode;
unsigned int iot_temp;
unsigned int caratcheck;
unsigned int stop;
unsigned int message_index;
extern char transmit_array[35];
volatile unsigned int awaiting_next_char;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
unsigned int read_ptr;
unsigned int stateIP;
unsigned int ip_ptr;
char nameIP[16];


// Global Variables
char process_buffer[25]; // Size for appropriate Command Length
char pb_index; // Index for process_buffer
void USCI_A0_transmit(void){ // Transmit Function for USCI_A0
// Contents must be in process_buffer
// End of Transmission is identified by NULL character in process_buffer
// process_buffer includes Carriage Return and Line Feed
 pb_index = 0; // Set Array index to first location
 UCA0IE |= UCTXIE; // Enable TX interrupt
 trans_enable = 0;
}

void Init_Serial_UCA0(char speed){
//------------------------------------------------------------------------------
// TX error (%) RX error (%)
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 4800 1 104 2 0xD6 -0.08 0.04 -0.10 0.14
// 8000000 9600 1 52 1 0x49 -0.08 0.04 -0.10 0.14
// 8000000 19200 1 26 0 0xB6 -0.08 0.16 -0.28 0.20
// 8000000 57600 1 8 10 0xF7 -0.32 0.32 -1.00 0.36
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// 8000000 460800 0 17 0 0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
// Configure eUSCI_A0 for UART mode
 UCA0CTLW0 = 0;
 UCA0CTLW0 |= UCSWRST ; // Put eUSCI in reset
 UCA0CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
 UCA0CTLW0 &= ~UCMSB; // MSB, LSB select
 UCA0CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
 UCA0CTLW0 &= ~UCPEN; // No Parity
 UCA0CTLW0 &= ~UCSYNC;
 UCA0CTLW0 &= ~UC7BIT;
 UCA0CTLW0 |= UCMODE_0;
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// UCA?MCTLW = UCSx + UCFx + UCOS16
/*
 if (speed == 'F') { // Fast Baud Rate 115,200
        UCA0BRW = 4;
        UCA0MCTLW = 0x5551;

    } else if (speed == 'S') { // Slow Baud Rate 9,600
        UCA0BRW = 52;
        UCA0MCTLW = 0x4911;
    }
*/
 UCA0BRW = 4 ; // 115,200 baud
UCA0MCTLW = 0x5551 ;


 UCA0CTLW0 &= ~UCSWRST ; // release from reset
UCA0TXBUF = 0x00; // Prime the Pump
 UCA0IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}

void Init_Serial_UCA1(char speed){
//------------------------------------------------------------------------------
// TX error (%) RX error (%)
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 4800 1 104 2 0xD6 -0.08 0.04 -0.10 0.14
// 8000000 9600 1 52 1 0x49 -0.08 0.04 -0.10 0.14
// 8000000 19200 1 26 0 0xB6 -0.08 0.16 -0.28 0.20
// 8000000 57600 1 8 10 0xF7 -0.32 0.32 -1.00 0.36
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// 8000000 460800 0 17 0 0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
// Configure eUSCI_A0 for UART mode
 UCA1CTLW0 = 0;
 UCA1CTLW0 |= UCSWRST ; // Put eUSCI in reset
 UCA1CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
 UCA1CTLW0 &= ~UCMSB; // MSB, LSB select
 UCA1CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
 UCA1CTLW0 &= ~UCPEN; // No Parity
 UCA1CTLW0 &= ~UCSYNC;
 UCA1CTLW0 &= ~UC7BIT;
 UCA1CTLW0 |= UCMODE_0;
// BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// UCA?MCTLW = UCSx + UCFx + UCOS16
/*
 if (speed == 'F') { // Fast Baud Rate 115,200
        UCA1BRW = 4;
        UCA1MCTLW = 0x5551;
        strcpy(iot_TX_buf, "115200");

    } else if (speed == 'S') { // Slow Baud Rate 9,600
        UCA1BRW = 52;
        UCA1MCTLW = 0x4911;
    }

 */
 UCA1BRW = 4 ; // 115,200 baud
 UCA1MCTLW = 0x5551 ;

 UCA1CTLW0 &= ~UCSWRST ; // release from reset
UCA1TXBUF = 0x00; // Prime the Pump
 UCA1IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}

#pragma vector = EUSCI_A0_VECTOR
__interrupt void eUSCI_A0_ISR(void){ //This interrupt is the interrupt relating to serial communication port UCA0
 //------------------------------------------------------------------------------
 // Interrupt name: eUSCI_A0_ISR
 // Description: This interrupt transmits and receives through UCA0
 //------------------------------------------------------------------------------
 char iot_receive;
// int i;
 char iot_temp;

     switch(__even_in_range(UCA0IV,0x08)){
     case 0: break; //Vector 0 - no interrupt

     case 2: { // Vector 2 – Rx0IFG
       //  awaiting_next_char = 0;
             iot_receive = UCA0RXBUF;
              iot_temp = iot_receive;
              UCA1TXBUF = iot_temp;
              if (awaiting_next_char == 1) {
                  // Inline movement handling logic
                  switch (iot_receive) {
                      case 'F':  // Forward
                          Forward_Fast();
                          strcpy(display_line[1], "Forward\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      case 'Y':  // Right turn
                          FastLeft();
                          strcpy(display_line[1], "Right\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      case 'L':  // Left turn
                          FastRight();
                          strcpy(display_line[1], "Left\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      case 'T':  // Generic turn
                          fastTurn();
                          strcpy(display_line[1], "Turn\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      case 'S':  // Stop
                          Wheels_OFF();
                          strcpy(display_line[1], "Stop\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      case 'R':  // Reverse
                          Reverse_ON();
                          strcpy(display_line[1], "Reverse\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      case 'A':
                          project_7();
                          strcpy(display_line[1], "line\r\n");  // Update middle line
                          lcd_BIG_mid();  // Set display mode
                          update_display = 1;  // Trigger display update
                          break;

                      default:  // Invalid command
                          Wheels_OFF();  // Stop the wheels for safety
                          break;
                  }
                  awaiting_next_char = 0;  // Reset flag
              } else if (iot_receive == '^') {
                  caratcheck = 1;
                  stop = 1;
                  awaiting_next_char = 1;  // Set flag to capture the next character
              } else {
                  // Normal character reception
                  IOT_Ring_Rx[iot_rx_wr++] = iot_receive;
                  if (iot_rx_wr >= sizeof(IOT_Ring_Rx)) {
                      iot_rx_wr = BEGINNING;
                  }
              }



            } break;
     case 4:{ // Vector 4 – Tx0IFG

         UCA0TXBUF = transmit_array[iot_tx];
         transmit_array[iot_tx++] = 0;
         if(transmit_array[iot_tx] == 0x00){
             UCA0IE &= ~UCTXIE;
             iot_tx = 0;

         }
     }break;
     default: break;
 }
}//------------------------------------------------------------------------------

#pragma vector = EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){ //This interrupt is the interrupt relating to serial communication port UCA1
 //------------------------------------------------------------------------------
 // Interrupt name: eUSCI_A1_ISR
 // Description: This interrupt transmits and receives through UCA1
 //------------------------------------------------------------------------------
 char usb_value;

//unsigned int message_index;
 switch(__even_in_range(UCA1IV,0x08)){
 char temp_usb;
 case 0: break; //Vector 0 - no interrupt
 case 2:{ // Vector 2 - Rx1IFG

 usb_value = UCA1RXBUF;

 if (usb_value == '^') {
     caratcheck = 1;
     stop = 1;
 //    UCA1IE &= ~UCTXIE;
 }

 if (stop != 1) {
     USB_Ring_Rx[usb_rx_wr++] = usb_value; // Add to Ring Buffer
         trans_enable = 1;
         temp_usb = usb_value;
         UCA0TXBUF = temp_usb;
         caratcheck = 0;
 } else{
 //  caret[message_index++] = usb_value;
     temp_usb = usb_value;
   //  UCA0TXBUF = caret[message_index++];
   //  UCA1IE &= ~UCTXIE;
    // UCA0IE &= ~UCTXIE;
     //UCA1TXBUF = [message_index++];
     stop = 0;
 }

 //flag
 if(usb_rx_wr >= sizeof(USB_Ring_Rx)){
 usb_rx_wr = BEGINNING;
 }


//temp = UCA1RXBUF;
 //UCA0TXBUF = temp;

// UCA0IE |= UCTXIE;
 }break;
 case 4:{ // Vector 4 - TX1IFG
 UCA1TXBUF = transmit_array[direct_iot++];
 if(direct_iot >= sizeof(IOT_Ring_Rx)){
 direct_iot = BEGINNING;
 }
 if(iot_rx_wr == direct_iot){
 UCA1IE &= ~UCTXIE;
}

 }break;
 default:
 break;
 }
 //------------------------------------------------------------------------------
}



