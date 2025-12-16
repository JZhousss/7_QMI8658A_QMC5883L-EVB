/**
  *  _____  _____  _      __ 
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    guitdk.c
  * @author  by Tim
  * @brief   Main program body
  * @version 
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 ¡¸Thunder Studio¡¹.
  * All rights reserved.</center></h2>
  *
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL  ¡¸Thunder Studio¡¹ BE LIABLE FOR ANY
  * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  ******************************************************************************
  */
	
/* Includes --------------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "guitdk.h"
#include "log.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/* Variables -------------------------------------------------------------------------------*/
/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/
/**
  * @brief      
  * @param[in]  
  * @param[out] 
  * @return     
  * @details    
  */
void guitdk_algo_visualizer(uint8_t type, const uint32_t * log_time, float param1,float param2,float param3,float param4,float param5,float param6, uint8_t flag)
{
  char cbuf[128];
  uint16_t start_time = 0;
	start_time = *log_time;
	float Temp= 26.93;
	
	if (type == 1)
	{
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT Acc=[%.3f, %.3f, %.3f]g AccBias=[%.3f, %.3f, %.3f]mg Accuracy=%d \r\n", 
						 start_time,
						 param1, param2, param3,		// Acc
						 param4, param5, param6,		// AccBias
						 flag
						);
		log_print_str(cbuf);		
	}else if (type == 2) {
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT Gyr=[%.3f, %.3f, %.3f]dps GyrBias=[%.3f, %.3f, %.3f]dps Temp=[%.2f]C Accuracy=%d \r\n", 
						 start_time,
						 param1, param2, param3,		// Gyr
						 param4, param5, param6,		// GyrBias
						 Temp,
						 flag
						);
		log_print_str(cbuf);	
	}else if (type == 3) {
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT Mag=[%.3f, %.3f, %.3f]uT MagBias=[%.3f, %.3f, %.3f]uT Accuracy=%d \r\n", 
						 start_time,
						 param1, param2, param3,		// Mag
						 param4, param5, param6,		// MagBias
						 flag
						);
		log_print_str(cbuf);	
	}else if (type == 4) {
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT 9Axis=[%f, %f, %f, %f] 9AxisAccuracy=[%f]deg \r\n", 
						 start_time,
						 param1, param2, param3, param4,		// Mag Quater
						 param5		// MagBias
						);
		log_print_str(cbuf);		
	}else if (type == 5) {
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT Euler9Axis=[%.2f, %.2f, %.2f]deg 9AxisAccuracy=[%f]deg \r\n", 
						 start_time,
						 param1, param2, param3, param4		// quaternions_to_angles
						);
		log_print_str(cbuf);		
	}
	else if (type == 6) {
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT 6Axis=[%f, %f, %f, %f] \r\n",
							start_time,
							param1, param2, param3,param4   // Quater
						);
		log_print_str(cbuf);	
	}else if (type == 7) {
		snprintf(cbuf, sizeof(cbuf), "[I] %d: OUTPUT Euler6Axis=[%.2f, %.2f, %.2f]deg \r\n",
							start_time,
							param1, param2, param3				// Euler
						);
		log_print_str(cbuf);			
	}else if (type == 8) {
		snprintf(cbuf, sizeof(cbuf), "[I] \r\n");
		log_print_str(cbuf);	
	}

}

