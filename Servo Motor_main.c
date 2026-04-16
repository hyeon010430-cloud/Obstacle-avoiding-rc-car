//Servo Motor_main.c
#include "tm4c123gh6pm.h"
 void SysTick_Wait(unsigned long delay); // SysTick_Wait 함수 선언
 void GPIO_Init(void);
 void Servo_SetAngle(unsigned long angle);
 void Systick_Init(void);
 void PLL_Init(void); // systemclock을 16M->80M으로 바꿔줌, 내장함수

// GPIO 초기화 함수
void GPIO_Init(void) {
    volatile int delay = 100000;
    SYSCTL_RCGCGPIO_R |= 0x01;         // Enable clock for PORTA
    while (delay > 0) {                // 클럭 활성화 대기
        delay--;
    }
    GPIO_PORTA_AMSEL_R &= ~0x20;       // PA5 아날로그 기능 비활성화
    GPIO_PORTA_PCTL_R &= ~0x00F00000;  // PA5 일반 GPIO
    GPIO_PORTA_DIR_R |= 0x20;          // PA5 출력 설정
    GPIO_PORTA_AFSEL_R &= ~0x20;       // PA5 대체기능 비활성화
    GPIO_PORTA_DEN_R |= 0x20;          // PA5 디지털 활성화
    GPIO_PORTA_DATA_R &= ~0x20;        // PA5 초기값 0
 }

void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;                          // SysTick 타이머 비활성화
    NVIC_ST_RELOAD_R = 15999999;                  // 100us 주기로 설정
    NVIC_ST_CURRENT_R = 0;                       // 현재 카운터 값을 0으로 초기화
    NVIC_SYS_PRI3_R = (NVIC_SYS_PRI3_R & 0x00FFFFFF) | 0x00000000;
    NVIC_ST_CTRL_R = 0x07;                       // SysTick 활성화, 코어 클럭 사용, 인터럽트 허용
}



void SysTick_Handler(void) {

}

 void SysTick_Wait(unsigned long delay) {
    if (delay > 0xFFFFFF) { // Reload 값 제한 (24비트)
        delay = 0xFFFFFF;
    }
    NVIC_ST_RELOAD_R = delay - 1;       // Reload 값 설정
    NVIC_ST_CURRENT_R = 0;             // 현재 값 초기화
    while ((NVIC_ST_CTRL_R & 0x00010000) == 0) {
        // COUNTFLAG가 1이 될 때까지 대기
    }
 }
 void Delay_1ms(unsigned long delay) {
    unsigned long i = 0;
    for (i = 0; i < delay; i++) {
        SysTick_Wait(80000); // 1ms 대기 (80MHz 기준)
    }
}


 // 서보 각도 제어 함수
void Servo_SetAngle(unsigned long angle) {
    // 각도에 따른 펄스 폭 계산
    unsigned long pulseWidth = ((angle-12) * 2000 / 180) + 500; 
    // HIGH 상태 유지 (펄스 폭 대기)
    GPIO_PORTA_DATA_R |= 0x20;       // PA5 HIGH
    SysTick_Wait(pulseWidth * 80);   // 펄스 폭 대기 (1μs = 80 클럭)
    // LOW 상태 유지 (나머지 주기 대기)
    GPIO_PORTA_DATA_R &= ~0x20;      // PA5 LOW
    SysTick_Wait(1600000 - (pulseWidth * 80)); // 나머지 주기 대기(20ms - 펄스 폭)
}
