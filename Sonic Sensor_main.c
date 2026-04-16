// Sonic Sensor_main.c
#include "tm4c123gh6pm.h"
#define SOUND_SPEED 343        // 음속 (m/s)

// 전역 변수
volatile int distance;        // 측정된 거리값 저장
volatile int triggerMeasurement = 0; // 거리 측정 플래그

// 함수 선언
void PLL_Init(void);                // PLL 초기화 함수
void SonicSensor_Init(void);        // 초음파 센서 초기화 함수
unsigned long MeasureDistance(void); // 거리 측정 함수
void DelayUs(unsigned long us);     // 마이크로초 단위 지연 함수
void Timer2_Init(void);             // Timer2 초기화 함수

// Timer2 초기화 함수
void Timer2_Init(void) {
    SYSCTL_RCGCTIMER_R |= 0x04;         // Timer2 클럭 활성화
    while ((SYSCTL_RCGCTIMER_R & 0x04) == 0) {};  // 안정화 대기

    TIMER2_CTL_R &= ~0x01;             // Timer2 비활성화
    TIMER2_CFG_R &= ~0xFF;             // 32비트 타이머 설정
    TIMER2_TAMR_R |= 0x12;             // 주기 모드 및 카운트 업 모드 설정
    TIMER2_TAILR_R = 1599999;          // 최대 카운트 값 설정 (20ms 주기 기준)
    TIMER2_IMR_R = 0x01;               // 타임아웃 인터럽트 활성화
    TIMER2_CTL_R |= 0x01;              // Timer2 활성화
    NVIC_EN0_R |= (1 << 23);           // NVIC에서 Timer2A 인터럽트 활성화
}

// Timer2 인터럽트 핸들러
void Timer2A_Handler(void) {
    TIMER2_ICR_R = 0x01;               // 타이머 타임아웃 플래그 클리어

    if (triggerMeasurement) {
        GPIO_PORTB_DATA_R |= 0x01;         // 트리거 핀(PB0) HIGH
        DelayUs(10);                       // 10us 대기
        GPIO_PORTB_DATA_R &= ~0x01;        // 트리거 핀 LOW
        MeasureDistance();                 // 거리 측정 실행
        triggerMeasurement = 0;            // 측정 플래그 리셋
    }
}

// 마이크로초 단위 지연 함수
void DelayUs(unsigned long us) {
    unsigned long i;
    us *= 80;  // 1us = 80 클럭 (80MHz 기준)
    for (i = 0; i < us; i++) {
        // 바쁜 대기 루프
    }
}

// 초음파 센서 초기화 함수
void SonicSensor_Init(void) {
    volatile unsigned long delay;

    // 포트 B 클럭 활성화
    SYSCTL_RCGC2_R |= 0x00000002;
    delay = SYSCTL_RCGC2_R; // 클럭 안정화 대기

    // 트리거 핀 (PB0) 설정
    GPIO_PORTB_AMSEL_R &= ~0x01;       // 아날로그 비활성화
    GPIO_PORTB_PCTL_R &= ~0x0000000F;  // GPIO로 설정
    GPIO_PORTB_DIR_R |= 0x01;          // 출력으로 설정
    GPIO_PORTB_AFSEL_R &= ~0x01;       // 대체 기능 비활성화
    GPIO_PORTB_DEN_R |= 0x01;          // 디지털 I/O 활성화

    // 에코 핀 (PB1) 설정
    GPIO_PORTB_AMSEL_R &= ~0x02;       // 아날로그 비활성화
    GPIO_PORTB_PCTL_R &= ~0x000000F0;  // GPIO로 설정
    GPIO_PORTB_DIR_R &= ~0x02;         // 입력으로 설정
    GPIO_PORTB_AFSEL_R &= ~0x02;       // 대체 기능 비활성화
    GPIO_PORTB_DEN_R |= 0x02;          // 디지털 I/O 활성화
}

// 거리 측정 함수
unsigned long MeasureDistance(void) {
    static unsigned long startTime = 0;      // 에코 신호 시작 시간
    static unsigned long endTime = 0;        // 에코 신호 종료 시간
    static unsigned long pulseWidth = 0;     // 펄스 폭
    float calculatedDistance = 0;            // 계산된 거리

    // 에코 핀(PB1)이 LOW에서 HIGH로 전환될 때까지 대기
    while (!(GPIO_PORTB_DATA_R & 0x02)) {
        // 에코 신호 시작 대기
    }
    startTime = TIMER2_TAV_R; // 시작 시간 기록

    // 에코 핀(PB1)이 HIGH에서 LOW로 전환될 때까지 대기
    while (GPIO_PORTB_DATA_R & 0x02) {
        // 에코 신호 종료 대기
    }
    endTime = TIMER2_TAV_R; // 종료 시간 기록

    // 타이머 오버플로우 처리
    if (endTime < startTime) {
        pulseWidth = (TIMER2_TAILR_R - startTime) + endTime;
    } else {
        pulseWidth = endTime - startTime;
    }

    pulseWidth = pulseWidth / 80;  // 펄스 폭을 1us 단위로 변환 (80MHz 기준)
    calculatedDistance = (((float)pulseWidth * 0.0343) / 2.0); // 거리 계산 (cm 단위)
    distance = (unsigned long)calculatedDistance; // 정수형 거리 저장

    return distance;
}
