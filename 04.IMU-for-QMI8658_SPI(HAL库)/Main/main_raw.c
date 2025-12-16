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

#include "qmi8658.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
typedef struct {
    short acc[3];
    short gyr[3];
}accGyroData_t;

accGyroData_t algo_imu;

/* Variables -------------------------------------------------------------------------------*/
volatile uint64_t system_period = 0;
uint8_t fail_cnt = 0;
uint8_t sucess_cnt = 0;

/* Prototypes ------------------------------------------------------------------------------*/
void qst_evb_imu_tim(void);

/* Functions -------------------------------------------------------------------------------*/

int main(void)
{    
	HAL_Init();
	SystemClock_Config();
	UsartInit(115200);
	MX_I2C1_Init(); 
	
	printf("**********************************************\n\r");
	printf("*		 Example Raw AG										        \n\r");
	printf("*    Compile time:  %s %s\n", __DATE__, __TIME__);
	printf("**********************************************\n\r");
  
	Qmi8658_init();
	
	while(1)
	{
		if (HAL_GetTick() - system_period >= 50)
		{
				system_period =  HAL_GetTick();
			
				qst_evb_imu_tim();
		}
	}
}

/**
 * @brief      
 * @param  
 * @retval 
 */
void qst_evb_imu_tim(void)
{
		unsigned char int_status = Qmi8658_readStatusInt();
		if(int_status == 0x01)
		{
			HAL_Delay(6);
		}
		if((int_status == 0x01)||(int_status == 0x03))
		{
			sucess_cnt++;
			
			Qmi8658_read_xyz_raw(algo_imu.acc, algo_imu.gyr, NULL);
			printf("{RAW-ACC:%0x,%0x,%0x}\n", algo_imu.acc[0], algo_imu.acc[1],  algo_imu.acc[2]);
			printf("{RAW-GYRO:%0x,%0x,%0x}\n", algo_imu.gyr[0], algo_imu.gyr[1], algo_imu.gyr[2]);
		}
		else
		{
			fail_cnt++;
			return;
		}
}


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
