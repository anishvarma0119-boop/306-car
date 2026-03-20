//------------------------------------------------------------------------------
//
//  Description: This file contains the Main Routine - "While" Operating System
//
//  Jim Carlson
//  Jan 2023
//  Built with Code Composer Version: CCS12.4.0.00007_win64
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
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

extern volatile unsigned int ADC_Channel;
extern volatile unsigned int ADC_Left_Det;
extern volatile unsigned int ADC_Right_Det;
extern volatile unsigned int ADC_Thumb;
unsigned int lol;
extern unsigned int whitespace;
extern unsigned int blackspace;
extern unsigned int counter;
extern unsigned int wait;
unsigned int average;
extern char IOT_Ring_Rx[11];
extern int iot_rx_wr;
extern char iot_TX_buf[11];
extern unsigned int iot_tx;
extern unsigned int direct_iot;
extern char USB_Ring_Rx[11];
extern unsigned int usb_rx_wr;
unsigned int Pointer;
unsigned int keep_transmitting;
unsigned int i;
char stay;
extern char speed;
extern unsigned int caratcheck;
 char process_buffer[25]; // Size for appropriate Command Length
 extern char transmit_array[35];
 extern unsigned int p9timer;
 extern unsigned int startp9;

#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED              (0x01) // RED LED 0
#define GRN_LED              (0x40) // GREEN LED 1
#define TEST_PROBE           (0x01) // 0 TEST PROBE
#define TRUE                 (0x01) //

// Function Prototypes
void main(void);
void Init_Conditions(void);
void Display_Process(void);
void Init_LEDs(void);
void Carlson_StateMachine(void);

  // Global Variables
volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
//extern volatile unsigned int Time_Sequence;
extern volatile char one_time;
unsigned int test_value;
char chosen_direction;
char change;
unsigned int wheel_move;
char forward;
extern unsigned int ready;
unsigned int IR;
extern unsigned int Time_Sequence;
extern unsigned int start_p7;
extern unsigned int p7timer;
unsigned int finaltime;
extern unsigned int trans_enable;
char word[11];
unsigned int point;

void main(void){

    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

//------------------------------------------------------------------------------
// Main Program
// This is the main routine for the program. Execution of code starts here.
// The operating system is Back Ground Fore Ground.
//
//------------------------------------------------------------------------------
  PM5CTL0 &= ~LOCKLPM5;
// Disable the GPIO power-on default high-impedance mode to activate
// previously configured port settings
  Init_Ports();                        // Initialize Ports
  Init_Clocks();                       // Initialize Clock System
  Init_Conditions();                   // Initialize Variables and Initial Conditions
  Init_Timers();                       // Initialize Timers
  Init_LCD();                          // Initialize LCD
  Init_ADC();
  Init_Serial_UCA1('a');
  Init_Serial_UCA0('a');

// Place the contents of what you want on the display, in between the quotes
// Limited to 10 characters per line
  strcpy(display_line[0], "          ");
  strcpy(display_line[1], "          ");
  strcpy(display_line[2], "          ");
  strcpy(display_line[3], "          ");
  display_changed = TRUE;
//  Display_Update(0,0,0,0);

  wheel_move = 0;
  forward = TRUE;
  event = NONE;
  state = WAIT;
  choice = NONE;
  instruction = 0;
  IR = 0;
  sw1_position = 0;
  sw2_position = 0;
  Pointer = 0;
  usb_rx_wr = 0;
  keep_transmitting = 0;
  strcpy(word, "word");

//------------------------------------------------------------------------------
// Beginning of the "While" Operating System
//------------------------------------------------------------------------------


  while(ALWAYS) {                       // Can the Operating system run
//      if(Last_Time_Sequence != Time_Sequence){
//          Last_Time_Sequence = Time_Sequence;
//          cycle_time++;
//          time_change = 1;
//       }

//         switch(event){
//             case STRAIGHT: // Straight
//                 Run_Straight();
//                 break;
//             case TIMER:
//                 Run_Timer();
//                 break;
//             case CIRCLE: // Circle
//                 Run_Circle();
//                 break; //
//             case TRIANGLE:
//                 Run_Triangle();
//                 break;
//             case FIGURE:
//                 Run_Figure();
//             default: break;
//       }
//       Carlson_StateMachine();            // Run a Time Based State Machine
//       Switches_Process();                // Check for switch state change
         Display_Process();                 // Update Display
         P3OUT ^= TEST_PROBE;               // Change State of TEST_PROBE OFF
         display_changed = TRUE;
/*
         if (p7timer == 1) {
                 UCA1IE |= UCTXIE;
                  UCA1TXBUF = word[point++];
             p7timer = 0;
         }
*/
if (trans_enable == 1) {
    trans_enable = 0;

  //  UCA1IE |= UCTXIE;           // Enable transmit interrupt to start transmission
}



if (Pointer != iot_rx_wr) {
    if (IOT_Ring_Rx[Pointer++] == '\n') {
        process_buffer[11] = '\0';
  //      strcpy(display_line[0], " Received ");
        strcpy(display_line[2], process_buffer);
        strcpy(iot_TX_buf, process_buffer);
        display_changed = TRUE;
        UCA0IE |= UCRXIE;
        UCA1IE |= UCRXIE; // Enable RX interrupt
        strcpy(process_buffer, "           ");
        i = 0;
    }
    else {
        process_buffer[i++] = IOT_Ring_Rx[Pointer-1];
    }
    if (Pointer >= sizeof(IOT_Ring_Rx)) {
        Pointer = 0;
    }
}


/*
         HEXtoBCD(p7timer);
         adc_line(1,3);
         HEXtoBCD(whitespace);
         adc_line(2,3);
         HEXtoBCD(blackspace);
         adc_line(3,3);
*/
         display_changed = TRUE;
         if (sw1_position == 1) {
             sw1_position = 0;
             if (IR) {
                 strcpy(display_line[3], "   LED OFF ");
                 IR = 0;
                 P2OUT &= ~IR_LED;
                 update_display = 1;
             } else {
                 strcpy(display_line[3], "   LED ON ");
                 IR = 1;
                 P2OUT |= IR_LED;
                 update_display = 1;
             }
         }

         if (sw2_position == 1) {
             switch (lol) {
                 case 0:
                     if (sw2_position == 1) {
                         whitespace = ((ADC_Left_Det + ADC_Right_Det) / 2) + 100;
                         lol = 1;
                         sw2_position = 0;
                     }
                     break;
                 case 1:
                     if (sw2_position == 1) {
                         blackspace = ((ADC_Left_Det + ADC_Right_Det) / 2) - 100;
                         lol = 2;
                         sw2_position = 0;
                     }
                     break;
                 default:
                     break;
             }
         }

  }


//------------------------------------------------------------------------------



}
void Boot_Up(void) {

}


