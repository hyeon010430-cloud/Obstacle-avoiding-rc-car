//DC_Motor.h
#ifndef DC_MOTOR_H
#define DC_MOTOR_H

// DC 모터 제어 함수 선언
void DC_Motor_Init(void);                    // 모터 초기화
void Set_DutyCycle_left(unsigned int duty); // 좌측 모터 듀티 사이클 설정
void Set_DutyCycle_right(unsigned int duty); // 우측 모터 듀티 사이클 설정
void SysTick_Handler(void);                 // SysTick 인터럽트 핸들러

extern volatile unsigned long HighLeft;
extern volatile unsigned long LowLeft;
extern volatile unsigned long HighRight;
extern volatile unsigned long LowRight;

#endif // DC_MOTOR_H
