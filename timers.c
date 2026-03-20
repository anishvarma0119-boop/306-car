/*
 * timerB0.c
 *
 *  Created on: Oct 1, 2024
 *      Author: anish
 */


#include "msp430.h"
#include <string.h>
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"
#include "movement.h"
#include "switches.h"
#include "timers.h"
#include "pwm.h"
#define BEGINNING (0)

volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
extern volatile unsigned int update_display_count;
extern volatile unsigned char update_display;
extern volatile unsigned int time_change;
unsigned int ip_ptr;
char  nameIP[16];
unsigned int stateIP;
unsigned int read_ptr;
unsigned int time_update;
unsigned int hex;
unsigned int backlight;
unsigned int counter;
unsigned int wait;
unsigned int Time_Sequence;
unsigned int start_p7;
unsigned int p7timer;
unsigned int p9timer;
unsigned int startp9;

extern char word[11];
extern unsigned int point;
char executed_one_second = FALSE;
char executed_three_seconds = FALSE;
char executed_four_seconds = FALSE;
char executed_five_seconds = FALSE;
char executed_six_seconds = FALSE;
char executed_seven_seconds = FALSE;
char executed_eight_seconds = FALSE;
extern unsigned int pb_index;
char transmit_array[20];
extern char IOT_Ring_Rx[11];
extern int iot_rx_wr;
extern char iot_TX_buf[11];
extern unsigned int iot_tx;
extern unsigned int direct_iot;
extern char USB_Ring_Rx[11];
extern unsigned int usb_rx_wr;
char state;

void Init_Timers(void) {
    Init_Timer_B0();
    Init_Timer_B3();

}

    //------------------------------------------------------------------------------
// Timer B0 initialization sets up both B0_0, B0_1-B0_2 and overflow
void Init_Timer_B0(void) {
    TB0CTL = TBSSEL__SMCLK; // SMCLK source
    TB0CTL |= TBCLR; // Resets TB0R, clock divider, count direction
    TB0CTL |= MC__CONTINOUS; // Continuous up
    TB0CTL |= ID__2; // Divide clock by 2
    TB0EX0 = TBIDEX__7; // Divide clock by an additional 7
    TB0CCR0 = TB0CCR0_INTERVAL; // CCR0
    TB0CCTL0 |= CCIE; // CCR0 enable interrupt
    // TB0CCR1 = TB0CCR1_INTERVAL; // CCR1
    // TB0CCTL1 |= CCIE; // CCR1 enable interrupt
    // TB0CCR2 = TB0CCR2_INTERVAL; // CCR2
    // TB0CCTL2 |= CCIE; // CCR2 enable interrupt
    TB0CTL &= ~TBIE; // Disable Overflow Interrupt
    TB0CTL &= ~TBIFG; // Clear Overflow Interrupt flag

}

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
#pragma vector = TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR(void){
//------------------------------------------------------------------------------
// TimerB0 0 Interrupt handler
//----------------------------------------------------------------------------
//...... Add What you need happen in the interrupt ......
    p9timer = 0;
    if(counter % 2 == 0){

        ADCCTL0 |= ADCSC;
        ADCCTL0 |= ADCENC; // Enable Conversions
    }
    wait++;
    counter++;
    Time_Sequence++;
    if (Time_Sequence % 40 == 0) {
        update_display = TRUE;
     //   Time_Sequence = 0;
            p7timer++;
            if (startp9 == 1) {
                p9timer++;
            }
    }

    if (counter >= 10) {
        update_display = 1;
        counter = 0;
    }
    if (p7timer > 1 && !executed_one_second) {
        P3OUT |= IOT_EN_CPU; // High after one second
        executed_one_second = TRUE; // Mark this block as executed
    }

    if (p7timer > 2 && !executed_three_seconds) {
        strcpy(transmit_array, "AT+CWRECONNCFG=5,100\r\n");
        pb_index = 0;
        UCA0IE |= UCTXIE;
        executed_three_seconds = TRUE; // Mark this block as executed
    }

    if (p7timer > 3 && !executed_four_seconds) {
        strcpy(transmit_array, "AT+SYSSTORE=0\r\n");
        pb_index = 0;
        UCA0IE |= UCTXIE;
        executed_four_seconds = TRUE; // Mark this block as executed
    }

    if (p7timer > 4 && !executed_five_seconds) {
        strcpy(transmit_array, "AT+CIPMUX=1\r\n");
        pb_index = 0;
        UCA0IE |= UCTXIE;
        executed_five_seconds = TRUE; // Mark this block as executed
    }

    if (p7timer > 5 && !executed_six_seconds) {
        strcpy(transmit_array, "AT+CIPSERVER=1,8081\r\n");
        pb_index = 0;
        UCA0IE |= UCTXIE;
        executed_six_seconds = TRUE; // Mark this block as executed
    }

    if (p7timer > 6 && !executed_eight_seconds) {
        strcpy(display_line[0], "  ncsu  ");
        strcpy(display_line[2], "10.153.58.161");
        strcpy(display_line[3], "  8081   ");

   //    strcpy(transmit_array, "AT+CIFSR\r\n");
      // state = TRUE;
       pb_index = 0;
       //UCA0IE |= UCTXIE;
        executed_eight_seconds = TRUE; // Mark this block as executed



    }

  if (state) {
    if (read_ptr != iot_rx_wr) {
                         if(!stateIP && transmit_array[read_ptr++] == '"') {
                             stateIP = 1;
                         }
                         else if(stateIP == 1) {
                             if(transmit_array[read_ptr] != '"'){
                             nameIP[ip_ptr++] = transmit_array[read_ptr++];
                         }
                             else {
                                 stateIP = 2;
                             }
                         }
                     }

                     if(read_ptr >= sizeof(transmit_array)){
                        read_ptr = BEGINNING;
                     }

                     if (stateIP == 2) {
                         strcpy(display_line[1], "    IP    ");
                         strncpy(display_line[2],nameIP, 10);
                         display_line[3][0] = nameIP[10];
                         display_line[3][1] = nameIP[11];
                         display_line[3][2] = nameIP[12];
                         display_line[3][3] = nameIP[13];
                         display_line[3][4] = nameIP[14];
                         display_changed = TRUE;
                     }

  }
    TB0CCR0 += TB0CCR0_INTERVAL; // Add Offset to TBCCR0
}
//----------------------------------------------------------------------------

#pragma vector=TIMER0_B1_VECTOR
__interrupt void TIMER0_B1_ISR(void){
//----------------------------------------------------------------------------
// TimerB0 1-2, Overflow Interrupt Vector (TBIV) handler
//----------------------------------------------------------------------------
    switch(__even_in_range(TB0IV,14)){
    case 0: break;
    case 2:
        TB0CCTL1 &= ~CCIE;
        P4IFG &= ~SW1;
        P4IE |= SW1;
        TB0CCTL0 |= CCIE;
    break;
    case 4:
        TB0CCTL2 &= ~CCIE;
        P2IFG &= ~SW2;
        P2IE |= SW2;
        TB0CCTL0 |= CCIE;
    break;
    case 14: // overflow
    break;
    default: break;
    }
//----------------------------------------------------------------------------
}

void Init_Timer_B3(void) {
    //------------------------------------------------------------------------------
    // SMCLK source, up count mode, PWM Right Side
    // TB3.1 P6.0 LCD_BACKLITE
    // TB3.2 P6.1 R_FORWARD
    // TB3.3 P6.2 R_REVERSE
    // TB3.4 P6.3 L_FORWARD
    // TB3.5 P6.4 L_REVERSE
    //------------------------------------------------------------------------------
     TB3CTL = TBSSEL__SMCLK; // SMCLK
     TB3CTL |= MC__UP; // Up Mode
     TB3CTL |= TBCLR; // Clear TAR

     PWM_PERIOD = WHEEL_PERIOD; // PWM Period [Set this to 50005]

     TB3CCTL1 = OUTMOD_7; // CCR1 reset/set
     LCD_BACKLITE_BRIGHTNESS = PERCENT_80; // P6.0 Right Forward PWM duty cycle

     TB3CCTL2 = OUTMOD_7; // CCR2 reset/set
     RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Right Forward PWM duty cycle

     TB3CCTL3 = OUTMOD_7; // CCR3 reset/set
     LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM duty cycle

     TB3CCTL4 = OUTMOD_7; // CCR4 reset/set
     RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM duty cycle

     TB3CCTL5 = OUTMOD_7; // CCR5 reset/set
     LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM duty cycle
    //------------------------------------------------------------------------------
}





