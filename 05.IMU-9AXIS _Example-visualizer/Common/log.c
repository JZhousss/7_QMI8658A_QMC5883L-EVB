/**
  *  _____  _____  _      __ 
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    log.c
  * @author  by Tim
  * @brief   
  * @version V1.0		
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 「Thunder Studio」.
  * All rights reserved.</center></h2>
  *
  *
  *
  *
  ******************************************************************************
  */
	
/* Includes --------------------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "stm32f1xx_hal.h"
#include "log.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/* Variables -------------------------------------------------------------------------------*/
/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/

int g_current_dbg_level = LOG_LEVEL_TOTAL;		//3

void log_fun(int level, const char *opt, const char* tag, int line, const char *func, const char *fmt, ...)
{
    if (level > g_current_dbg_level) {
            char msg_buf[128];
            va_list ap; 
            va_start(ap,fmt);                                                                       
            sprintf(msg_buf,"%s/%s (%d): %s() ",opt, tag, line, func);
            vsprintf(msg_buf+strlen(msg_buf),fmt,ap);
            fprintf(stderr,"%s\n",msg_buf); /* 输出到标准输出 */
            va_end(ap);
    }
}

/**
  * @brief     	设置打印级别 
  * @param[in]  level = 0, All; 
								level = 1, W/I/E/F; 
								level = 2, I/E/F; 
  * @return     
  * @details    
  */
void log_ModuleDebugInit(int level)
{
    g_current_dbg_level = level;
}

/**
  * @brief     	Hex转Hex字符串 
  * @param[in]  
  * @param[out] 
  * @return     
  * @details    
  */
void log_hextoHexStr(uint8_t* data,uint32_t length) 
{
    for(uint32_t i=0;i<length;i++) {
        printf("%02x ",data[i]);
    }
    printf("\n\r");
}

/**
  * @brief  
  * @param  
  * @retval 
  */
uint32_t * log_get_time( void )
{
    static uint32_t time[1] = { 0 };
		time[0] = HAL_GetTick();
		
    return time;
}

/**
  * @brief     	Output a text string via serial interface
  * @param[in]  str	pointer to a string of characters to be output
  * @return     
  * @details    This function prints debug information to the console.
  */
void log_print_str(char *str) 
{
	printf(str);
}