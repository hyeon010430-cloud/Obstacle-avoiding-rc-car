#include "tm4c123gh6pm.h"

// 초기화 함수들
void DC_Motor_Init(void); // 모터 제어용 GPIO 핀 초기화
void Set_DutyCycle(unsigned char duty); // 듀티 사이클 설정 함수
void SysTick_Handler(void); // SysTick 인터럽트 핸들러
void PLL_Init(void); // PLL 초기화
void Timer0_Init(void); // 왼쪽 바퀴 타이머 초기화
void Timer1_Init(void); // 오른쪽 바퀴 타이머 초기화

// PWM 신호 관련 전역 변수
volatile unsigned long HighLeft = 40000;  // 왼쪽 모터 HIGH 지속 시간
volatile unsigned long LowLeft = 40000;   // 왼쪽 모터 LOW 지속 시간
volatile unsigned long HighRight = 40000; // 오른쪽 모터 HIGH 지속 시간
volatile unsigned long LowRight = 40000;  // 오른쪽 모터 LOW 지속 시간

// 타이머 및 핸들러 초기화
void Timer0_Init(void) {
    SYSCTL_RCGCTIMER_R |= 0x01;       // Timer0 클럭 활성화
    while ((SYSCTL_RCGCTIMER_R & 0x01) == 0) {}; // 클럭 안정화 대기

    TIMER0_CFG_R &= ~0xFF;            // 32비트 타이머 구성
    TIMER0_TAMR_R |= 0x02;            // 주기 타이머 모드
    TIMER0_TAILR_R = 3999999;         // 50ms 주기 설정
    TIMER0_IMR_R = 0x01;              // 타임아웃 인터럽트 활성화
    TIMER0_CTL_R |= 0x01;             // 타이머 활성화
    NVIC_EN0_R |= 0x00080000;         // NVIC에서 IRQ 19 활성화
}

void Timer1_Init(void) {
    SYSCTL_RCGCTIMER_R |= 0x02;       // Timer1 클럭 활성화
    while ((SYSCTL_RCGCTIMER_R & 0x02) == 0) {}; // 클럭 안정화 대기

    TIMER1_CFG_R &= ~0xFF;            // 32비트 타이머 구성
    TIMER1_TAMR_R |= 0x02;            // 주기 타이머 모드
    TIMER1_TAILR_R = 3999999;         // 50ms 주기 설정
    TIMER1_IMR_R = 0x01;              // 타임아웃 인터럽트 활성화
    TIMER1_CTL_R |= 0x01;             // 타이머 활성화
    NVIC_EN0_R |= 0x00200000;         // NVIC에서 IRQ 21 활성화
}

// Timer0 핸들러 (왼쪽 모터 제어)
void Timer0A_Handler(void) {
    static int leftMotorToggle = 0;
    TIMER0_ICR_R = 0x01;               // 타이머 타임아웃 플래그 클리어

    if (leftMotorToggle == 0) {        // HIGH 상태
        GPIO_PORTB_DATA_R |= 0x40;     // PB6 High (왼쪽 모터 ON)
        TIMER0_TAILR_R = HighLeft - 1; // HIGH 시간 유지
        leftMotorToggle = 1;
    } else {                           // LOW 상태
        GPIO_PORTB_DATA_R &= ~0x40;    // PB6 Low (왼쪽 모터 OFF)
        TIMER0_TAILR_R = LowLeft - 1;  // LOW 시간 유지
        leftMotorToggle = 0;
    }
}

// Timer1 핸들러 (오른쪽 모터 제어)
void Timer1A_Handler(void) {
    static int rightMotorToggle = 0;
    TIMER1_ICR_R = 0x01;               // 타이머 타임아웃 플래그 클리어

    if (rightMotorToggle == 0) {       // HIGH 상태
        GPIO_PORTB_DATA_R |= 0x80;     // PB7 High (오른쪽 모터 ON)
        TIMER1_TAILR_R = HighRight - 1; // HIGH 시간 유지
        rightMotorToggle = 1;
    } else {                           // LOW 상태
        GPIO_PORTB_DATA_R &= ~0x80;    // PB7 Low (오른쪽 모터 OFF)
        TIMER1_TAILR_R = LowRight - 1;  // LOW 시간 유지
        rightMotorToggle = 0;
    }
}

// GPIO 포트 초기화 (PB6, PB7을 모터 제어 핀으로 설정)
void DC_Motor_Init(void) {
    SYSCTL_RCGCGPIO_R |= 0x02;        // PORTB 클럭 활성화
    while ((SYSCTL_PRGPIO_R & 0x02) == 0) {}; // 클럭 안정화 대기
    GPIO_PORTB_AMSEL_R &= ~0xC0;      // 아날로그 기능 비활성화
    GPIO_PORTB_PCTL_R &= ~0xFF000000; // GPIO 핀으로 설정
    GPIO_PORTB_DIR_R |= 0xC0;         // PB6, PB7 출력 설정
    GPIO_PORTB_AFSEL_R &= ~0xC0;      // 대체 기능 비활성화
    GPIO_PORTB_DEN_R |= 0xC0;         // 디지털 출력 활성화
    GPIO_PORTB_DATA_R &= ~0xC0;       // 초기 출력 LOW
}

// 듀티 사이클 설정 (왼쪽 모터)
void Set_DutyCycle_left(unsigned int duty) {
    duty = duty + 1;
    if (duty >= 100) duty = 99;         // 듀티 사이클 제한
    else if (duty < 1) duty = 1;        // 최소 듀티 사이클 제한
    HighLeft = (8000000 * duty) / 100;  // HIGH 시간 계산
    LowLeft = (8000000 * (100-duty)) / 100; // LOW 시간 계산
}

// 듀티 사이클 설정 (오른쪽 모터)
void Set_DutyCycle_right(unsigned int duty) {
    duty = duty + 2;
    if (duty >= 100) duty = 99;         // 듀티 사이클 제한
    else if (duty < 1) duty = 1;        // 최소 듀티 사이클 제한
    HighRight = (8000000 * duty) / 100; // HIGH 시간 계산
    LowRight = (8000000 * (100-duty)) / 100; // LOW 시간 계산
}

/*
void SysTick_Handler(void) {
    switch (MotorToggle) {
        case 0:  // 좌측 모터 제어
            if (GPIO_PORTB_DATA_R & 0x40) {  // PB6 (좌측 모터 High)
                GPIO_PORTB_DATA_R &= ~0x40;  // PB6 Low
                NVIC_ST_RELOAD_R = LowLeft - 1; // LowLeft 지속 시간 설정
            } else {  // PB6 (좌측 모터 Low)
                GPIO_PORTB_DATA_R |= 0x40;   // PB6 High
                NVIC_ST_RELOAD_R = HighLeft - 1; // HighLeft 지속 시간 설정
            }
            MotorToggle = 1;  // 다음 주기에 우측 모터 처리
            break;

        case 1:  // 우측 모터 제어
            if (GPIO_PORTB_DATA_R & 0x80) {  // PB7 (우측 모터 High)
                GPIO_PORTB_DATA_R &= ~0x80;  // PB7 Low
                NVIC_ST_RELOAD_R = LowRight - 1; // LowRight 지속 시간 설정
            } else {  // PB7 (우측 모터 Low)
                GPIO_PORTB_DATA_R |= 0x80;   // PB7 High
                NVIC_ST_RELOAD_R = HighRight - 1; // HighRight 지속 시간 설정
            }
            MotorToggle = 0;  // 다음 주기에 좌측 모터 처리
            break;
    }
}


void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;                          // SysTick 타이머 비활성화
    NVIC_ST_RELOAD_R = 799999;                  // 1ms 주기로 들어옴 
    NVIC_ST_CURRENT_R = 0;                       // 현재 카운터 값을 0으로 초기화
    NVIC_ST_CTRL_R = 0x07;                       // SysTick 활성화, 코어 클럭 사용, 인터럽트 허용
} */
