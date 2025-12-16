/**
  *
  ******************************************************************************
  * @file    main.c
  * @author  Tim
  * @brief   Main program body
	*
	* 		
	*                    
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
#define SUPPORT_MATLAB											0
#define KSCALE_GYRO_64_RANGE 								0.01745f
#define FIXMAX_GYRO_THR											0.5
#define MAX_ACCE_THR												1000 + 25 //1g+ 		
#define MAX_GYRO_THR												(FIXMAX_GYRO_THR + KSCALE_GYRO_64_RANGE )
#define MIX_GYRO_THR												(-FIXMAX_GYRO_THR - KSCALE_GYRO_64_RANGE)

#ifndef abs
#define Abs(a)                        ((a) > 0 ? (a) : -(a)) /*!< Absolute value */
#endif

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
typedef struct {
    float acc[3];
    float gyr[3];
}accGyroData_t;

accGyroData_t algo_imu;

float mag[3] = {10.25,10.36,11.52};
float bar[2] = {100.0,101.0};
float temp[1] = {25.5};
/* Variables -------------------------------------------------------------------------------*/
volatile uint64_t system_period = 0;
uint8_t fail_cnt = 0;
uint8_t sucess_cnt = 0;
static uint32_t sample_count = 0;

static uint32_t sec = 0;
static uint32_t msc = 0;

/* Prototypes ------------------------------------------------------------------------------*/
void qst_evb_imu_tim(void);
void timer_tick_event(void);
int motion_wakeup(float acc[3], float gyro[3]);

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
	Qmi8658_enableWakeOnMotion(Qmi8658_Int1_high,Qmi8658WomThreshold_low,2);
	
	while(1)
	{
		if (HAL_GetTick() - system_period >= 1)
		{
				system_period =  HAL_GetTick();
			
//			  Qmi8658_readStatus0();
//			  Qmi8658_readStatus1();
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
	  uint8_t ret_val = 0;
	
	  int16_t buff[13];
	
		unsigned char int_status = Qmi8658_readStatusInt();
//		if(int_status == 0x01)
//		{
//			HAL_Delay(6);
//		}
//		if((int_status == 0x01)||(int_status == 0x03))
		{
			sucess_cnt++;
			
			Qmi8658_read_xyz(algo_imu.acc, algo_imu.gyr, NULL);
			
	#if  SUPPORT_MATLAB
      buff[0]  = sec;
      buff[1]  = msc * (1000.0f / 1000);
      buff[2]  = (int16_t)(algo_imu.gyr[0] * 935); // +- 34.906585 * 935
      buff[3]  = (int16_t)(algo_imu.gyr[1] * 935);
      buff[4]  = (int16_t)(algo_imu.gyr[2] * 935);
      buff[5]  = (int16_t)(algo_imu.acc[0] * 835); // +- 39.2 * 835
      buff[6]  = (int16_t)(algo_imu.acc[1] * 835);
      buff[7]  = (int16_t)(algo_imu.acc[2] * 835);
      buff[8]  = (int16_t)(mag[0] * 65);  // +- 500 * 65
      buff[9]  = (int16_t)(mag[1] * 65);
      buff[10] = (int16_t)(mag[2] * 65);
      buff[11] = (int16_t)(bar[0] * 26);  // +- 1260 * 26
      buff[12] = (int16_t)(bar[1] * 100);
      kSerial_SendPacket(NULL, buff, 13, KS_I16);			
	#endif 	
			
			printf("{ACC:%f, %f, %f}\n", algo_imu.acc[0], algo_imu.acc[1],  algo_imu.acc[2]);
			printf("{GYRO:%f, %f, %f}\n", algo_imu.gyr[0], algo_imu.gyr[1], algo_imu.gyr[2]);
			
			
			// 唤醒
			ret_val = motion_wakeup(algo_imu.acc, algo_imu.gyr);
			if(ret_val) 
			{
				printf("is motion wakeup... \r\n");
			}
		}
//		else
//		{
//			fail_cnt++;
//			return;
//		}
}

static float mow_Value2 = 0;
double acc_x = 0, acc_y = 0, acc_z  = 0, mow_Value1 = 0;

int motion_wakeup(float acc[3], float gyro[3])
{
	 int retval = 0;
	
		acc_x = Abs(algo_imu.acc[0]);
		acc_y = Abs(algo_imu.acc[1]);
		acc_z = Abs(algo_imu.acc[2]);
	
		mow_Value1 = acc_x + acc_y + acc_z;
	  printf("{mow_Value1:%f}\n", mow_Value1);
		mow_Value2 = algo_imu.gyr[2];
	
	if (mow_Value1 >= MAX_ACCE_THR)
	{
		if ((mow_Value2 <= MAX_GYRO_THR)&&(mow_Value2 >= MIX_GYRO_THR))
		{
			retval = 1;
			}else {
				retval = 0;
		}
	}
	 
	 return retval;	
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
