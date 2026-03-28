#include "main.h"
#include "app_gnss.h"
#include "stdint.h"
#include <string.h>
#include "stdlib.h"
#include "stdio.h"

extern UART_HandleTypeDef huart1;
extern RTC_HandleTypeDef hrtc;
#define GNSS_MSG_SZ 512
uint8_t msg[GNSS_MSG_SZ];
uint8_t gnss_rx_buffer[GNSS_MSG_SZ];
volatile uint8_t gnss_data_ready = 0;
uint32_t last_gps_tick = 0;
uint8_t is_time_trusted = 0; 

static   GPRMC_INFO_t  gprmc ;

void GNSS_Hardware_init(void)
{
    HAL_GPIO_WritePin(GPIOA, WAKEUP_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, RESET_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(GPIOA, RESET_Pin, GPIO_PIN_SET);
}

void GNSS_init(void)
{
    GNSS_Hardware_init();

    // when DMA has done its job call this function My_gnss_callback
    HAL_UART_RegisterRxEventCallback(&huart1, My_GNSS_Callback);

    // Start the first reception
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, gnss_rx_buffer, GNSS_MSG_SZ);
}


void GNSS_PROCESS(void)
{
	char *ptr = strstr((char *)gnss_rx_buffer, "GPRMC");

	if(ptr == NULL)
	{
		//PRINT_INFO("ERROR getting time ");
		return ;
	}

	char hr[3] = { ptr[6], ptr[7], '\0'};
	char m[3] = {ptr[8], ptr[9], '\0'};
	char s[3] = {ptr[10], ptr[11], '\0'};

	gprmc.utc.hh = atoi (hr);
	gprmc.utc.mm = atoi(m) ;
	gprmc.utc.ss = atoi(s) ;

	gprmc.status = ptr[17] ;

	if (gprmc.status == 'A')
	{
                is_time_trusted = 1;
                last_gps_tick = HAL_GetTick(); // Record the time of this fix
                Sync_Internal_RTC();           // Update the hardware clock
		snprintf((char *)msg, GNSS_MSG_SZ, "UTC :\t\t[%02d:%02d:%02d ]\n\r", gprmc.utc.hh,  gprmc.utc.mm,  gprmc.utc.ss);
		PRINT_INFO(msg);
	 }
	else 
        {
             PRINT_INFO("GPS searching \r\n");   
	}
}

void Sync_Internal_RTC(void)
{
  RTC_TimeTypeDef stime = {0};
  
  stime.Hours = gprmc.utc.hh ;
  stime.Minutes = gprmc.utc.mm;
  stime.Seconds = gprmc.utc.ss;
  stime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  stime.StoreOperation = RTC_STOREOPERATION_RESET;
  
  HAL_RTC_SetTime(&hrtc, &stime, RTC_FORMAT_BIN);
  
}

// this function runs whenever data is available.
void My_GNSS_Callback(UART_HandleTypeDef *huart, uint16_t size)
{
    if(huart->Instance == USART1)			// check UART1
    {
        // Add a null terminator so it's a valid string
        gnss_rx_buffer[size] = '\0';
        gnss_data_ready = 1;

        // Restart the DMA Robot and take more data
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, gnss_rx_buffer, GNSS_MSG_SZ);
    }
}
