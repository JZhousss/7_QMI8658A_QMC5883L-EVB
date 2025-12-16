#ifndef __MAIN_H
#define __MAIN_H

#include "stm32f1xx_hal.h"
#include "stm32f1xx_clk.h"

typedef struct {
    float acc[3];
    float gyr[3];
	  short mag[3];
}accGyroData_t;


extern void Error_Handler(char *file, uint32_t line);


#endif
