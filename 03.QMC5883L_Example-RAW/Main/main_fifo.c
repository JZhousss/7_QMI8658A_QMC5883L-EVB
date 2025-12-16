/**
  *
  ******************************************************************************
  * @file    main.c
  * @author  Tim
  * @brief   Main program body
	*
	* 		此例程展示了如何将原始加速度数据转换为重力加速度(m/s2); 
	*                     将陀螺仪数据转换为角速度(rad/s)
	*
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 [Thunder Electronics Studio]. 
	* All rights reserved.</center></h2>

  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL  FOXTAR BE LIABLE FOR ANY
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
#include "kSerial.h"

#include "qmi8658.h"

/* Define ----------------------------------------------------------------------------------*/
/* MATLAB serial Oscilloscope */
#define SUPPORT_MATLAB											1

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/


uint8_t accGyroData[1204] = {0x00};
/* Variables -------------------------------------------------------------------------------*/
volatile uint64_t system_period = 0;
uint8_t fail_cnt = 0;
uint8_t sucess_cnt = 0;
static uint32_t sample_count = 0;

unsigned short fifo_bytes = 0;

#if  SUPPORT_MATLAB
static uint32_t sec = 0;
static uint32_t msc = 0;
#endif

/* Prototypes ------------------------------------------------------------------------------*/
void qst_evb_imu_tim(void);
void timer_tick_event(void);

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
  
	timer_init(timer_tick_event);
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
		int16_t buff[13];
		int16_t i = 0;
	
		unsigned char int_status = Qmi8658_readStatusInt();
		if(int_status == 0x01)
		{
			HAL_Delay(6);
		}
		if((int_status == 0x01)||(int_status == 0x03))
		{
			sucess_cnt++;
			
      Qmi8658_read_fifo(accGyroData,&fifo_bytes);
			//Qmi8658_read_fifo(accGyroData);
			
			for(i = 0; i < fifo_bytes;i++ )
			{
				printf("%d \n", accGyroData[i]);
			}
		}
		else
		{
			fail_cnt++;
			return;
		}
}

/**
 * @brief
 * @param  
 * @retval 
 */
void timer_tick_event( void )
{
  sample_count++;
  if (++msc == 1000) {
    msc = 0;
    sec++;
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
