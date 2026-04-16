// MCU_main.c
#include "tm4c123gh6pm.h"
#include "DC_Motor.h"
#include "Servo_Motor.h"
#include "Sonic_Sensor.h"

// 초기화 함수들 선언
void PLL_Init(void); 
void SysTick_Init(void);
void Timer0_Init(void); 
void Timer1_Init(void); 
void Timer2_Init(void);

// 절대값 계산 함수 (음수를 양수로 변환)
int abs_custom(int x) {
    return (x < 0) ? -x : x;
}

// 속도 조정 함수
void AdjustSpeed(int left_distance, int right_distance) {
    // 좌측과 우측 거리 차이 계산
    int distance_diff = left_distance - right_distance;
    int speed_adjustment = abs_custom(distance_diff) +2;

    // 차이가 너무 크면 7로 고정
    if (speed_adjustment > 7) { 
        speed_adjustment = 7;
    }

    // 좌측이 더 가까우면 우측과 좌측 속도를 조정
    if (left_distance < right_distance) {
        Set_DutyCycle_right(30); 
        Set_DutyCycle_left(30 + speed_adjustment); 
    } else if (left_distance > right_distance){
        Set_DutyCycle_left(30); 
        Set_DutyCycle_right(30 + speed_adjustment);
    } else {
			Set_DutyCycle_right(35);
		  Set_DutyCycle_left(35);
  		}
		}
// 거리 측정 함수 (세 개의 각도에서 거리 측정 후 최솟값 반환)
int MinDistance(int angle1, int angle2, int angle3) {
    int distance_1, distance_2, distance_3, min_distance;
    
    // 첫 번째 각도에서 거리 측정
    Servo_SetAngle(angle1);
    Delay_1ms(150);  // 센서 준비 시간
    triggerMeasurement = 1;  // 측정 트리거
    Delay_1ms(20);  // 안정화 시간
    distance_1 = distance;  // 거리 값 저장

    // 두 번째 각도에서 거리 측정
    Servo_SetAngle(angle2);
    Delay_1ms(55);
    triggerMeasurement = 1;
    Delay_1ms(20);
    distance_2 = distance;

    // 세 번째 각도에서 거리 측정
    Servo_SetAngle(angle3);
    Delay_1ms(55);
    triggerMeasurement = 1;
    Delay_1ms(20);
    distance_3 = distance;

    // 3번 측정한 값 중 최솟값 반환
    min_distance = distance_1;
    if (distance_2 < min_distance) min_distance = distance_2;
    if (distance_3 < min_distance) min_distance = distance_3;

    return min_distance;  // 최솟값 반환
}

// 메인 함수
int main(void) {
    int left_min_distance;
    int right_min_distance;

    // 초기화 함수 호출
    PLL_Init();           // PLL 초기화
    SonicSensor_Init();   // 초음파 센서 초기화
    DC_Motor_Init();      // DC 모터 초기화
    GPIO_Init();          // 서보 모터 GPIO 초기화
    SysTick_Init();       // SysTick 초기화
    Timer0_Init();        // 왼쪽 바퀴 타이머 초기화
    Timer1_Init();        // 오른쪽 바퀴 타이머 초기화
    Timer2_Init();        // 초음파 센서 타이머 초기화
    Delay_1ms(500);       // 초기 지연 시간
    Servo_SetAngle(90);   // 서보 초기화

    // 초기 Duty Cycle 설정 (모터 속도 설정)
    Set_DutyCycle_right(60);
    Set_DutyCycle_left(60);

    while (1) {
        // 좌측 거리 측정 (130도, 160도, 130도의 최솟값)
        left_min_distance = MinDistance(130, 160, 130);
	 
        // 우측 거리 측정 (50도, 20도, 50도의 최솟값)
        right_min_distance = MinDistance(50, 20, 50);

        // 모터 속도 조정
        AdjustSpeed(left_min_distance, right_min_distance);
    }
}



