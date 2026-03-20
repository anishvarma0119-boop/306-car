/*
 * movement.c
 *
 *  Created on: Sep 29, 2024
 *      Author: anish
 */


#include  "msp430.h"
#include  <string.h>
#include  "functions.h"
#include  "LCD.h"
#include  "ports.h"
#include "macros.h"
#include "movement.h"
#include "switches.h"
#include "timers.h"
#include "adc.h"
#include "pwm.h"
volatile unsigned int ADC_Channel;
volatile unsigned int ADC_Left_Det;
volatile unsigned int ADC_Right_Det;
volatile unsigned int ADC_Thumb;
extern unsigned int wait;
unsigned int blackspace;
unsigned int whitespace;
extern unsigned int p9timer;
extern unsigned int startp9;
extern volatile char display_changed;
extern char display_line[4][11];
unsigned int p6;
extern char process_buffer[25]; // Size for appropriate Command Length


void project_7(void) {

    switch (p6) {
    case 0:
/*
        if (ADC_Right_Det < 750 && ADC_Left_Det < 750) {
            Forward_ON();
        }
        else {
            Wheels_OFF();
            p6 = 1;
        }*/
        if (ADC_Right_Det < blackspace && ADC_Left_Det < blackspace) {
            Forward_Fast();
        }
        else {
            Wheels_OFF();
            p6 = 1;
            wait = 0;
        }
        break;
    case 1:
        if (wait >= 20) {
            wait = 0;
            p6 = 2;
        }
     break;
    case 2:
        if (ADC_Left_Det < blackspace - 50) {
            fastTurn();
            p6 = 3;
        } else {
            p6 = 3;
            wait = 0;
        }
        break;
    case 3:
        if (ADC_Left_Det > blackspace && ADC_Right_Det > blackspace) {
            Forward_ON();
            strcpy(display_line[3],"turnidiot");
            display_changed = TRUE;
        }
        else {
            p6 = 4;
        }
        break;
    case 4:
        if (ADC_Left_Det > blackspace && ADC_Right_Det < blackspace) {
            TurnLeft();
            p6 = 3;
        }
        else if (ADC_Left_Det < blackspace && ADC_Right_Det > blackspace) {
            TurnRight();
            p6 = 3;
        }

        else {
            p6 = 5;
        }
        break;
    case 5:
        Turn();
        p6 = 3;
        default: break;

    }
}

void end_case(void){
 Forward_OFF();
 state = WAIT;
 event = NONE;
}

void Forward_OFF(void){
    P6OUT &= ~R_FORWARD;
    P6OUT &= ~L_FORWARD;
}
void Forward_Fast (void) {
    RIGHT_FORWARD_SPEED = FAST; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = FAST; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void Forward_ON(void){
    RIGHT_FORWARD_SPEED = RIGHT_WHEEL_SLOW; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = LEFT_WHEEL_SLOW; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void Wheels_OFF(void){
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void Reverse_ON(void){
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = FAST; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = FAST; // P6.4 Left Reverse PWM OFF
}
void Turn(void){
    RIGHT_FORWARD_SPEED = RIGHT_WHEEL_SLOW; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = LEFT_WHEEL_SLOW; // P6.4 Left Reverse PWM OFF
}
void CircleStraight(void) {
    RIGHT_FORWARD_SPEED = SLOW; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = SLOW; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void TurnRight(void){
    RIGHT_FORWARD_SPEED = RIGHT_WHEEL_SLOW; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void TurnLeft(void){
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = LEFT_WHEEL_SLOW; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void FastLeft(void) {
    RIGHT_FORWARD_SPEED = FAST; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = LEFT_WHEEL_SLOW; // P6.4 Left Reverse PWM OFF
}
void FastRight(void) {
    RIGHT_FORWARD_SPEED = WHEEL_OFF; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = FAST; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = RIGHT_WHEEL_SLOW; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
/*
void AdjustRight (void) {
    RIGHT_FORWARD_SPEED = Right_ADJ; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = SLOW; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
void AdjustLeft (void) {
    RIGHT_FORWARD_SPEED = SLOW; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = Left_ADJ; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = WHEEL_OFF; // P6.4 Left Reverse PWM OFF
}
*/
void fastTurn(void) {
    RIGHT_FORWARD_SPEED = Right_TURN; // P6.1 Right Forward PWM ON amount
    LEFT_FORWARD_SPEED = WHEEL_OFF; // P6.2 Left Forward PWM ON amount
    RIGHT_REVERSE_SPEED = WHEEL_OFF; // P6.3 Right Reverse PWM OFF
    LEFT_REVERSE_SPEED = Left_TURN; // P6.4 Left Reverse PWM OFF
}
void Spin_CW(void){
    P6OUT |= R_FORWARD;
    P6OUT &= ~L_FORWARD;
    P6OUT &= ~R_REVERSE;
    P6OUT |= L_REVERSE;
}
void Spin_CCW(void){
    P6OUT &= ~R_FORWARD;
    P6OUT |= L_FORWARD;
    P6OUT |= R_REVERSE;
    P6OUT &= ~L_REVERSE;
}


void Handle_Movement(char command) {
    switch (command) {

        case 'F':  // Forward
                Forward_Fast();

                break;

        case 'Y':  // Right turn
            FastLeft();
            break;

        case 'L':  // Left turn
            FastRight();
            break;

        case 'T':  // Generic turn
            fastTurn();
            break;

        case 'S':  // Stop
            Wheels_OFF();
            break;

        case 'R':  // Reverse
            Reverse_ON();
            break;
        case 'A':
            project_7();
        break;

        default:  // Invalid command
            Wheels_OFF();  // Stop the wheels for safety
            break;
    }
}








