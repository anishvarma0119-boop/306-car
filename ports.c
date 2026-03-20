/*
 * ports.c
 *
 *  Created on: Sep 16, 2024
 *      Author: anish
 */
#include  "msp430.h"
#include  <string.h>
#include  "functions.h"
#include  "LCD.h"
#include  "ports.h"
#include "macros.h"

void enable_interrupts(void);
void Init_Ports(void) {
    Init_Port1();
    Init_Port2();
    Init_Port3(USE_GPIO);
    Init_Port4();
    Init_Port5();
    Init_Port6();
}
void Init_Port1(void) {
    P1DIR = 0x00; // Set P1 direction to input
    P1OUT = 0x00; // P1 set Low
    P1SEL0 &= ~RED_LED; // Set RED_LED as GP I/O
    P1SEL1 &= ~RED_LED; // Set RED_LED as GP I/O
    P1OUT |= RED_LED; // Set Red LED On
    P1DIR |= RED_LED; // Set Red LED direction to output
    P1SELC |= V_A1_SEEED; // ADC input for A1_SEEED

    P1SELC |= V_DETECT_L; // ADC input for V_DETECT_L

    P1SELC |= V_DETECT_R; // ADC input for V_DETECT_R
    P1SELC |= V_A4_SEEED; // ADC input for V_A4_SEEED
    P1SELC |= V_THUMB; // ADC input for V_THUMB
    P1SEL0 |= UCA0TXD; // UCA0TXD pin
    P1SEL1 &= ~UCA0TXD; // UCA0TXD pin
    P1SEL0 |= UCA0RXD; // UCA0RXD pin
    P1SEL1 &= ~UCA0RXD; // UCA0RXD pin
}
void Init_Port2(void){ // Configure Port 2
//------------------------------------------------------------------------------
 P2OUT = 0x00; // P2 set Low
 P2DIR = 0x00; // Set P2 direction to output
 P2SEL0 &= ~SLOW_CLK; // SLOW_CLK GPIO operation
 P2SEL1 &= ~SLOW_CLK; // SLOW_CLK GPIO operation
 P2OUT &= ~SLOW_CLK; // Initial Value = Low / Off
 P2DIR |= SLOW_CLK; // Direction = output
 P2SEL0 &= ~CHECK_BAT; // CHECK_BAT GPIO operation
 P2SEL1 &= ~CHECK_BAT; // CHECK_BAT GPIO operation
 P2OUT &= ~CHECK_BAT; // Initial Value = Low / Off
 P2DIR |= CHECK_BAT; // Direction = output
 P2SEL0 &= ~IR_LED; // P2_2 GPIO operation
 P2SEL1 &= ~IR_LED; // P2_2 GPIO operation
 P2OUT |= IR_LED; // Initial Value = Low / Off
 P2DIR |= IR_LED; // Direction = output
 P2SEL0 &= ~SW2; // SW2 Operation
    P2SEL1 &= ~SW2; // SW2 Operation
    P2OUT |= SW2; // Configure pullup resistor
    P2DIR &= ~SW2; // Direction = input
    P2REN |= SW2; // Enable pullup resistor
    P2IES |= SW2;
    P2IFG & ~SW2;
    P2IE |= SW2;
 P2SEL0 &= ~IOT_RUN_RED; // IOT_RUN_CPU GPIO operation
 P2SEL1 &= ~IOT_RUN_RED; // IOT_RUN_CPU GPIO operation
 P2OUT &= ~IOT_RUN_RED; // Initial Value = Low / Off
 P2DIR |= IOT_RUN_RED; // Direction = output
 P2SEL0 &= ~DAC_ENB; // DAC_ENB GPIO operation
 P2SEL1 &= ~DAC_ENB; // DAC_ENB GPIO operation
 P2OUT |= DAC_ENB; // Initial Value = High
 P2DIR |= DAC_ENB; // Direction = output
 P2SEL0 &= ~LFXOUT; // LFXOUT Clock operation
 P2SEL1 |= LFXOUT; // LFXOUT Clock operation
 P2SEL0 &= ~LFXIN; // LFXIN Clock operation
 P2SEL1 |= LFXIN; // LFXIN Clock operation
 //------------------------------------------------------------------------------
}

void Init_Port3(char smclk) {
    //initialize p3
       P3OUT = 0x00;
       P3DIR = 0x00;

       // Port 3 pin0 Test Probe
       P3SEL0 &= ~TEST_PROBE;
       P3SEL1 &= ~TEST_PROBE;
       P3OUT &= ~TEST_PROBE;
       P3DIR |= TEST_PROBE;

       // Port 3 pin 1 OA2O
       P3SEL0 |= OA2O;
       P3SEL1 |= OA2O;

       // Port 3 pin 2 OA2N
       P3SEL0 |= OA2N;
       P3SEL1 |= OA2N;

       // Port 3 Pin 3 OA2P
       P3SEL0 |= OA2P;
       P3SEL1 |= OA2P;

       // Port 3 Pin 4 SMCLK
       P3SEL0 &= ~SMCLK;
       P3SEL1 &= ~SMCLK;
       P3DIR |= SMCLK;
       // Port 3 Pin 5 DAC_CNTL
       P3SEL0 &= ~DAC_CNTL;
       P3SEL1 &= ~DAC_CNTL;
       P3DIR |= DAC_CNTL;
       P3OUT &= ~DAC_CNTL;

       // Port 3 Pin 6 IOT_LINK_CPU
       P3SEL0 &= ~IOT_LINK_CPU;
       P3SEL1 &= ~IOT_LINK_CPU;
       P3DIR |= IOT_LINK_CPU;
       P3OUT &= ~IOT_LINK_CPU;

       // Port 3 Pin 7 IOT_EN_CPU
       P3SEL0 &= ~IOT_EN_CPU;
       P3SEL1 &= ~IOT_EN_CPU;
       P3DIR |= IOT_EN_CPU;
       P3OUT &= ~IOT_EN_CPU;

}

        void Init_Port4(void){ // Configure PORT 4
        //------------------------------------------------------------------------------
         P4OUT = 0x00; // P4 set Low
         P4DIR = 0x00; // Set P4 direction to output
         P4SEL0 &= ~RESET_LCD; // RESET_LCD GPIO operation
         P4SEL1 &= ~RESET_LCD; // RESET_LCD GPIO operation
         P4OUT &= ~RESET_LCD; // Initial Value = Low / Off
         P4DIR |= RESET_LCD; // Direction = output
         P4SEL0 &= ~SW1; // SW1 GPIO operation
         P4SEL1 &= ~SW1; // SW1 GPIO operation
         P4OUT |= SW1; // Configure pullup resistor
         P4DIR &= ~SW1; // Direction = input
         P4REN |= SW1; // Enable pullup resistor
         P4IES |= SW1;
         P4IFG & ~SW1;
         P4IE |= SW1;
         P4SEL0 |= UCA1TXD; // USCI_A1 UART operation
         P4SEL1 &= ~UCA1TXD; // USCI_A1 UART operation
         P4SEL0 |= UCA1RXD; // USCI_A1 UART operation
         P4SEL1 &= ~UCA1RXD; // USCI_A1 UART operation
         P4SEL0 &= ~UCB1_CS_LCD; // UCB1_CS_LCD GPIO operation
         P4SEL1 &= ~UCB1_CS_LCD; // UCB1_CS_LCD GPIO operation
         P4OUT |= UCB1_CS_LCD; // Set SPI_CS_LCD Off [High]
         P4DIR |= UCB1_CS_LCD; // Set SPI_CS_LCD direction to output
         P4SEL0 |= UCB1CLK; // UCB1CLK SPI BUS operation
         P4SEL1 &= ~UCB1CLK; // UCB1CLK SPI BUS operation
         P4SEL0 |= UCB1SIMO; // UCB1SIMO SPI BUS operation
         P4SEL1 &= ~UCB1SIMO; // UCB1SIMO SPI BUS operation
         P4SEL0 |= UCB1SOMI; // UCB1SOMI SPI BUS operation
         P4SEL1 &= ~UCB1SOMI; // UCB1SOMI SPI BUS operation
         //------------------------------------------------------------------------------
        }

void Init_Port5(void){
    P5OUT = 0x00;
    P5DIR = 0x00;

    //P0 V_BAT
    P5SEL0 &= ~V_BAT; //gpio v_bat
    P5SEL1 &= ~V_BAT;  //gpio v_bat
    P5OUT &= ~V_BAT; //low output
    P5DIR |= V_BAT; //set to output

    //P1 V_5
    P5SEL0 &= ~V_5; //GPIO V_5
    P5SEL1 &= ~V_5;
    P5OUT &= ~V_5; //low output
    P5DIR |= V_5; // set to output


    //P2 V_DAC
    P5SEL0 &= ~V_DAC; //GPIO V_DAC
    P5SEL1 &= ~V_DAC; //GPIO V_DAC
    P5OUT &= ~V_DAC; //low output
    P5DIR |= V_DAC; //set to output

    //P3 V_3
    P5SEL0 &= ~V_3; //GPIO V_3.3
    P5SEL1 &= ~V_3; //GPIO V_3.3
    P5OUT &= ~V_3; //low output
    P5DIR |= V_3; //set to output



    //P4 IOT_BOOT_CPU
    P5SEL0 &= ~IOT_BOOT_CPU; //GPIO IOT_BOOT_CPU
    P5SEL1 &= ~IOT_BOOT_CPU; //GPIO IOT_BOOT_CPU
    P5OUT |= IOT_BOOT_CPU; // Low output
    P5DIR |= IOT_BOOT_CPU; //Set to output

}

void Init_Port6(void){
    P6OUT = 0x00;
    P6DIR = 0x00;

    //pin 6.0 LCD configured for pwm, sel0 = 0, sel1 = 1, dir = 1
        P6SEL0 |= LCD_BACKLITE; //configure gp i/o
        P6SEL1 &= ~LCD_BACKLITE;
        //P6OUT |= LCD_BACKLITE; //initial low
        P6DIR |= LCD_BACKLITE; //dir out

        //pin 6.1 R_FORWARD
        P6SEL0 |= R_FORWARD; //configure gp i/o
        P6SEL1 &= ~R_FORWARD;
        //P6OUT &= ~R_FORWARD; //init low so car does not immediately drive
        P6DIR |= R_FORWARD; //dir out

        //pin 6.2 L_FORWARD
        P6SEL0 |= L_FORWARD; //configure gp i/o
        P6SEL1 &= ~L_FORWARD;
        //P6OUT &= ~L_FORWARD; //init low so car does not immediately drive
        P6DIR |= L_FORWARD; //dir out

        //pin 6.3 R_REVERSE
        P6SEL0 |= R_REVERSE; //configure gp i/o
        P6SEL1 &= ~R_REVERSE;
        //P6OUT &= ~R_REVERSE; //init low, dont blow up motors
        P6DIR |= R_REVERSE; //dir out

        //pin 6.4 L_REVERSE
        P6SEL0 |= L_REVERSE; //configure gp i/o
        P6SEL1 &= ~L_REVERSE;
        //P6OUT &= ~L_REVERSE; //init low, dont blow up motors
        P6DIR |= L_REVERSE; //dir out

    //P6_5
    P6SEL0 &= ~P6_5;
    P6SEL1 &= ~P6_5;
    P6OUT &= ~P6_5;
    P6DIR |= P6_5;

    //GRN_LED
    P6SEL0 &= ~GRN_LED;
    P6SEL1 &= ~GRN_LED;
    P6OUT &= ~GRN_LED;
    P6DIR |= GRN_LED;

}

