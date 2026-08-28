/*
 * timer.h
 *
 *  Created on: Oct 30, 2025
 *      Author: ALCIDES_RAMOS
 */

#ifndef LIBRERIAS_TIMER_H_
#define LIBRERIAS_TIMER_H_

#include "main.h"
#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"
#include "string.h"
#include "math.h"

//incluya libreria de sensores usados en la interrupcion del timer
#include "Frecuencia.h"
#include "adc_x.h"
#include "uart.h"

extern float frecuencia,rpm;

//DEFINA TIMER A USAR
#define TIM_INT TIM3
#define htim_INT htim3


extern UART_HandleTypeDef huart1;




extern uint32_t tiempo_imu;
extern TIM_HandleTypeDef htim_INT;

extern  uint32_t tmicros;
extern float tmilis;
extern  uint16_t VAR;

void TIMER_INIT();
void TIMER_MIDE();
void TIMER_PROCEDIMIENTOS();


#endif /* LIBRERIAS_TIMER_H_ */
