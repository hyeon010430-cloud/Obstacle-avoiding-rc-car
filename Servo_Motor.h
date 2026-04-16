#ifndef SERVO_MOTOR_H
#define SERVO_MOTOR_H

// 서보 모터 제어 함수 선언
void GPIO_Init(void);                        // GPIO 초기화
void Servo_SetAngle(unsigned long angle);    // 서보 각도 제어
void SysTick_Wait(unsigned long delay);      // SysTick 대기 함수
void Delay_1ms(unsigned long delay);         // 1ms 단위 대기

#endif // SERVO_MOTOR_H
