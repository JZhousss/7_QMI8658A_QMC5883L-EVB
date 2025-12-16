/**
  *
  ******************************************************************************
  * @file    main.c
  * @author  Tim
  * @brief   Main program body
	*						
	*		  此例程仅实现从寄存器读取原始数据，寄存器是一个16位的，由于最高位是符号位，
	* 故而数据寄存器的输出范围是-7FFF~7FFF ,也即是-32767~32767。此时的数据并没有做
	* 单位g 和 °/s 的精度换算
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 [Thunder Electronics Studio]. 
	* All rights reserved.</center></h2>

  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL  [Thunder Electronics Studio] BE LIABLE FOR ANY
  * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  */


/* Includes --------------------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "driver_key.h"
#include "driver_usart.h"
#include "driver_i2c.h"

#include "qmc5883.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
typedef struct {
    short mag[3];
}MagnetData_t;

MagnetData_t algo_imu;

/* Variables -------------------------------------------------------------------------------*/
volatile uint64_t system_period = 0;
uint8_t fail_cnt = 0;
uint8_t sucess_cnt = 0;

/* Prototypes ------------------------------------------------------------------------------*/


/* Functions -------------------------------------------------------------------------------*/

int main(void)
{    
	HAL_Init();
	SystemClock_Config();
	MX_USART2_UART_Init(115200);
	MX_I2C2_Init(); 
	
	printf("**********************************************\n\r");
	printf("*		 Example Raw Magnet						  					\n\r");
	printf("*    Compile time:  %s %s\n", __DATE__, __TIME__);
	printf("**********************************************\n\r");
  
	QMC5883L_InitConfig();
	
	while(1)
	{
		//QMC5883L_GetData(algo_imu.mag);
		
		QMC5883L_ConvertrawData();
		
		//printf("{MAG:%0x,%0x,%0x} \r\n", algo_imu.mag[0], algo_imu.mag[1],  algo_imu.mag[2]);
	}
}

/**
 * @brief      
 * @param  
 * @retval 
 */



/**
 * @brief		Error_Handler		
 * @details	程序错误处理函数
 * @param  
 * @retval 
 */
void Error_Handler(char *file, uint32_t line)
{
  if (line == 0){
    return;
  }	
  __disable_irq();
  while (1)
  {
  }

}
