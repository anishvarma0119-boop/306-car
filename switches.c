/*
 * switches.c
 *
 *  Created on: Sep 23, 2024
 *      Author: Anish
 */
//-----------------------------------------------------------------------------

#define caseGPIO (0)
#define caseSMCLK (1)


#include "msp430.h"
#include <string.h>
#include "functions.h"
#include "LCD.h"
#include "ports.h"
#include "macros.h"
#include "movement.h"
#include "timers.h"
#include "switches.h"

extern  char IOT_Ring_Rx[11];
extern char USB_Ring_Rx[11];
extern char display_line[4][11];
extern char display_changed;
extern volatile unsigned int update_display;
extern int backlight;

    #pragma vector=PORT4_VECTOR
    __interrupt void switchP4_interrupt(void){
        // Switch 1
        if (P4IFG & SW1) {
            P4IFG &= ~SW1; // IFG SW1 cleared
            P4IE &= ~SW1;
            TB0CCR1 = TB0R + SW1_DEBOUNCE_TIME;
            TB0CCTL1 |= CCIE;
            TB0CCTL0 &= ~CCIE;
            sw1_position = 1;
            count_debounce_SW1 = 0;
        }
    }
    #pragma vector=PORT2_VECTOR
    __interrupt void switchP2_interrupt(void){
        // Switch 2
        if (P2IFG & SW2) {
            P2IFG &= ~SW2; // IFG SW2 cleared
            P2IE &= ~SW2;
            TB0CCR2 = TB0R + SW2_DEBOUNCE_TIME;
            TB0CCTL2 |= CCIE;
            TB0CCTL0 &= ~CCIE;
            sw2_position = 1;
            count_debounce_SW2 = 0;
        }
    }

/*
void Switches_Process(void) {
    //-----------------------------------------------------------------------------
    // This function calls the individual Switch Functions
    //-----------------------------------------------------------------------------
    Switch1_Process();
    Switch2_Process();
}

void Switch1_Select(void) {
    // Function to switch between SMCLK and GPIO modes
    switch (curr_state) {  // Switch based on the current state
        case caseSMCLK:  // If the current state is SMCLK
            curr_state = caseGPIO;  // Change the state to GPIO
            Init_Port3(USE_GPIO);  // Initialize Port 3 to use GPIO
            break;
        case caseGPIO:  // If the current state is GPIO
            curr_state = caseSMCLK;  // Change the state to SMCLK
            Init_Port3(USE_SMCLK);  // Initialize Port 3 to use SMCLK
            break;
        default:
            break;  // Default case does nothing
    }


    display_changed = TRUE;
    return;
}

void Switch2_Select(void) {
    GO = 1;
    return;
}

void Switch1_Process(void) {
    if (!(P4IN & SW1)) {
        sw1_position = 1; // button has been pressed, set to 1
        Switch1_Select(); // call button press state machine

        if (P4IN & SW1) { // button in released state, set it back to 0
            sw1_position = 0;
        }
    }
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void Switch2_Process(void) {
    //-----------------------------------------------------------------------------
    // Switch 2 Configurations
    //-----------------------------------------------------------------------------
    if (sw2_position != 1) {
        if (!(P2IN & SW2)) {
            sw2_position = 1;
            Switch2_Select();
        }
    }

    if (sw2_position == 1) {
        if (P2IN & SW2) {
            sw2_position = 0;
            strcpy(display_line[3], "          ");
            display_changed = TRUE;
        }
    }
}
//-----------------------------------------------------------------------------
*/
