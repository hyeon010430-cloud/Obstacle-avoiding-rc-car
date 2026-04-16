//Sonic_Sensor.h
#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include "tm4c123gh6pm.h"

#define SOUND_SPEED 343 // 음속

// 전역 변수
extern volatile unsigned long distance;         // 측정된 거리값
extern volatile unsigned long triggerMeasurement; // 측정 플래그
extern volatile unsigned int isMeasuring; // 전역 변수 참조


// 함수 선언
void PLL_Init(void);
void SysTick_Init(void);
void SonicSensor_Init(void);
unsigned long MeasureDistance(void);
void DelayUs(unsigned long us);

#endif // ULTRASONIC_SENSOR_H
