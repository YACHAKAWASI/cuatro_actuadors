#ifndef _ACTUATOR_MOTOR_PINS_H_
#define _ACTUATOR_MOTOR_PINS_H_

/* Numeración BCM (wiringPiSetupGpio) */

/* Motor A (ENA, IN1, IN2) */
#define MOTOR_A_IN1 26
#define MOTOR_A_IN2 19
#define MOTOR_A_EN  27

/* Motor B (ENB, IN3, IN4) */
#define MOTOR_B_IN1 23
#define MOTOR_B_IN2 24
#define MOTOR_B_EN  25

/* Motor C (ENC, IN1, IN2) - Segundo Driver L298N */
#define MOTOR_C_IN1 16
#define MOTOR_C_IN2 20
#define MOTOR_C_EN  21

/* Motor D (END, IN3, IN4) - Segundo Driver L298N */
#define MOTOR_D_IN1 5
#define MOTOR_D_IN2 6
#define MOTOR_D_EN  13

#endif /* _ACTUATOR_MOTOR_PINS_H_ */


