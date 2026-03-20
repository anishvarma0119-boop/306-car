    /*
 * macros.h
 *
 *  Created on: Sep 16, 2024
 *      Author: anish
 */

#define PROJECT_02_MACROS_H_
#define PROJECT_02_MACROS_H_
#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED              (0x01) // RED LED 0
#define GRN_LED              (0x40) // GREEN LED 1
#define TEST_PROBE           (0x01) // 0 TEST PROBE
#define TRUE                 (0x01) //
#define FALSE                (0x00)
#define USE_GPIO (0x00)
#define USE_SMCLK (0x01)

#define PWM_PERIOD (TB3CCR0)
#define LCD_BACKLITE_BRIGHTNESS (TB3CCR1)
#define RIGHT_FORWARD_SPEED     (TB3CCR2)
#define LEFT_FORWARD_SPEED      (TB3CCR3)
#define RIGHT_REVERSE_SPEED     (TB3CCR4)
#define LEFT_REVERSE_SPEED      (TB3CCR5)

#define WHEEL_PERIOD (50005)
#define WHEEL_OFF (0)
#define SLOW (6000)
#define FAST (12000)
#define LEFT_WHEEL_SLOW (5000)
#define RIGHT_WHEEL_SLOW (5000)
#define Right_TURN         (9000)
#define Left_TURN          (9000)
#define MEDIUM          (19000)
#define PERCENT_100 (50000)
#define PERCENT_80 (45000)

