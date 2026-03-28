#ifndef APP_GNSS_H_
#define APP_GNSS_H_

#include "main.h" // This tells the file what "HAL" commands are

typedef enum
{
	Parse_success,
	Parse_failure
}parse_status;

typedef struct
{
	uint8_t hh ;
	uint8_t mm;
	uint8_t ss;
} UTC_INFO_t ;

typedef struct
{
	UTC_INFO_t utc ;
	uint8_t status ;
	int32_t date ;
	uint8_t flag ;
} GPRMC_INFO_t ;

void GNSS_Hardware_Init(void);
void GNSS_init();
void GNSS_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size);
void GNSS_Parse(void);
void GNSS_PROCESS(void);
void My_GNSS_Callback(UART_HandleTypeDef *huart, uint16_t size);
void Sync_Internal_RTC(void);

#endif /* APP_GNSS_H_ */
