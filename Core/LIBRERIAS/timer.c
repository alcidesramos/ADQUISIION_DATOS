
/*
 * timer.h
 *
 *  Created on: May 1, 2025
 *      Author: ALCIDES_RAMOS
 */
#include "timer.h"

uint32_t pasos1;
float frecuencia,rpm;
char texto1[100];


uint32_t tmicros;
uint16_t VAR;
float tmilis;
float voltaje;

//LO QUE  SE REALIZA EN EL TIEMPO DE MEUSTTREO
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	//mira si el timer desead0
	 if (htim->Instance == TIM_INT)
	 {
  	 	   //IMU
		 TIMER_PROCEDIMIENTOS();
	 }
			 /* Prevent unused argument(s) compilation warning */
		  UNUSED(htim);

		  /* NOTE : This function should not be modified, when the callback is needed,
		            the HAL_TIM_PeriodElapsedCallback could be implemented in the user file
		   */
}

void TIMER_PROCEDIMIENTOS()
{
	//COLOQUE LOS PROCEDIMIENTOS  USAR ACORDE  SENSORES
	     //lea las frecuencia
 if (FREC1.frec_leida==0) frecuencia=0;
	else
	frecuencia=FREC1.frec_muestreo/FREC1.frec_leida;
//coloca la leida en cero para otra lectura
	FREC1.frec_leida=0;

  if(adc1_flag==1)
  {
  
    adc1_flag=0;
    //float voltaje=adc1_codigo[0]*3.3f/4095.0f;

    /*sprintf(texto1, "ADC Values: %u, %.1f\r\n\r\n", adc1_codigo[0],frecuencia);
	//manda serial si desea		
		uartx_write_text(&huart1, texto1);
*/
     //osciloscopio serial
	sprintf(texto1,"%u,%.1f\r",VAR,frecuencia);
	uartx_write_text(&huart1, texto1);

		 	  	  //para teleplot
		 	 /* sprintf(texto1,">IN:%u\n",VAR);
		 	  	uartx_write_text(&huart1, texto1);
				 sprintf(texto1,">OUT:%.1f\n",frecuencia);
		 	  	uartx_write_text(&huart1, texto1);*/
	ADC_Read_DMA(&hadc1, adc1_canales, adc1_codigo);

  }
}

void TIMER_INIT()
{
	HAL_TIM_Base_Start_IT(&htim_INT);
}


//MIDO   TIEMPO DE ESOS PROCEDIEMTOS
void TIMER_MIDE()
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
	    pasos1=(HAL_RCC_GetSysClockFreq()/1000000);//le el cristal pasa a us

	    // INICIA CONTADOR
	    	    DWT->CYCCNT=0;
	    	    TIMER_PROCEDIMIENTOS();
	    	    tmicros= (DWT->CYCCNT / pasos1);//retrona los us
                 tmilis=tmicros/1000.0f;
}






