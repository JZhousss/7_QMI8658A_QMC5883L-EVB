/**
  *
  ******************************************************************************
  * @file    main.c
  * @author  Tim
  * @brief   
	*
	* 1. 此例程展示了加速度计和陀螺仪零偏标定的方法。 
	* 2. 这里的零偏指常值漂移，使用多次测量的均值进行补偿                   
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
#include <stdbool.h>
#include <math.h>

#include "main.h"
#include "driver_key.h"
#include "driver_usart.h"
#include "driver_i2c.h"
#include "kSerial.h"
#include "draw_api.h"

#include "qmi8658.h"
#include "qmc5883.h"
#include "Calibration.h"
#include "algo.h"

/* Define ----------------------------------------------------------------------------------*/
/* MATLAB serial Oscilloscope */
#define SUPPORT_MATLAB											0

/* Macro -----------------------------------------------------------------------------------*/
#define CENTRAL_DISPLAY_X			(70)	
#define CENTRAL_DISPLAY_Y			(38)

/* Typedef ---------------------------------------------------------------------------------*/
accGyroData_t imu_rawData;
accGyroData_t algo_imu;

extern euler_param_t eulerAngle; 

float mag[3] = {10.25,10.36,11.52};
float bar[2] = {100.0,101.0};
float temp[1] = {25.5};
int lineid[]={1,2,2,3,3,4,4,1,5,6,6,7,7,8,8,5,8,4,7,3,6,2,5,1,1,3,2,4};//连接顺序
/* Variables -------------------------------------------------------------------------------*/
uint8_t Menu_Num = 0;
volatile uint64_t system_period = 0;
static uint32_t sample_count = 0;


#if  SUPPORT_MATLAB
static uint32_t sec = 0;
static uint32_t msc = 0;
#endif

extern bool start_calibation_flag;

/* Prototypes ------------------------------------------------------------------------------*/
void qst_evb_imu_tim(void);
void timer_tick_event(void);

void Sytm_Delayus_init(uint8_t SYSCLK);
void rotate(float* obj, float x, float y, float z);

/* Functions -------------------------------------------------------------------------------*/

/**
 * @brief   :
 * @param   :  
 * @retva   : 
 */
int main(void)
{    
	HAL_Init();
	SystemClock_Config();
	//MX_USART1_UART_Init(115200);
	MX_USART2_UART_Init(921600);
	MX_I2C1_Init(); 
	
#ifdef	USE_OLED_EVB
	MX_I2C2_Init(); 
	oled_Init();
#endif
	
	printf("**********************************************\n\r");
	printf("*		 Example Visualizer										    \n\r");
	printf("*    Compile time:  %s %s\n", __DATE__, __TIME__);
	printf("**********************************************\n\r");
  
	Qmi8658_init();
	QMC5883L_InitConfig();
#ifdef	USE_OLED_EVB
	ClearScreen();
#endif	
	while(1)
	{
		float cube[8][3]={{-20,-20,-20},{-20,20,-20},{20,20,-20},{20,-20,-20},{-20,-20,20},{-20,20,20},{20,20,20},{20,-20,20}};//各点坐标
		uint8_t x0,y0,x1,y1,i= 0;
		
		switch (Menu_Num)
    {
    	case 0: /*加速度陀螺仪传感器校准*/
				printf("Acceleration gyroscope sensor calibration...\n\r");
				if (start_calibation_flag)
				{
					Cali_imu_Setzero();      
				}
				if (!start_calibation_flag)
				{
					Menu_Num = 1;
				}
    		break;
				
    	case 1:	/*地磁传感器校准*/
				printf("Geomagnetic sensor calibration, please rotate the '8' font...\n\r");
			  HAL_Delay(10000);
			
				while(QMC5883_Calculate_Flag>1)
				{
					QMC5883L_GetData(algo_imu.mag);
					QMC5883L_Calculate();					
				}
				if (QMC5883_Calculate_Flag == 1)
				{
					Menu_Num = 2;
				}
    		break;
				
			case 2: /* 加速度陀螺仪零偏校准 && 地磁校准 */		
				if ((!start_calibation_flag) && (QMC5883_Calculate_Flag == 1))
				{
					qst_evb_imu_tim();
					Cali_imu_UpdateAhrsData();
#ifdef	USE_OLED_EVB					
					ClearScreen();

					for(uint8_t i=0; i<8; i++)
					rotate(cube[i], eulerAngle.roll/180, eulerAngle.pitch/180, eulerAngle.yaw/180);
					for(uint8_t i=0; i<28; i+=2)
					{
						x0 = CENTRAL_DISPLAY_X+cube[lineid[i]-1][0];
						y0 = CENTRAL_DISPLAY_Y+cube[lineid[i]-1][1];
						x1 = CENTRAL_DISPLAY_X+cube[lineid[i+1]-1][0];
						y1 = CENTRAL_DISPLAY_Y+cube[lineid[i+1]-1][1];
						DrawLine(x0, y0, x1, y1);
					}				
					UpdateScreen();	
#endif					
				}					
				break;
				
    	default: 	
    		break;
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
		Qmi8658_read_acc_xyz(imu_rawData.acc);
		Qmi8658_read_gyro_xyz(imu_rawData.gyr);
	
		QMC5883L_GetData(algo_imu.mag);
}

/**
  * @brief  
  * @param  None
  * @retval None
  */
void Sytm_Delayus_init(uint8_t SYSCLK)
{
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);     //SysTick频率为HCLK
}

/**
 * @brief   :
 * @param   :  
 * @retva   : 
 */
uint32_t	SystemGetMirco(void)
{
	return	HAL_GetTick()* 1000 + (SysTick->LOAD - SysTick->VAL) / 64;
}

/**
 * @brief   :
 * @param   :  
 * @retva   : *a ,get the transformed value once.
 */
float *matconv(float *a, float b[3][3]){
    float res[3];
    int i;
    for(i=0; i<3; ++i)
        res[i] = b[i][0] * a[0] + b[i][1] * a[1] + b[i][2] * a[2];
    for(i=0; i<3; ++i)
        a[i] = res[i];
    return a;
}

/**
 * @brief   : rotate function:Rotate points in solid space in the order z, y, x axes.
 * @param   :  
 * @retva   : 
 * @details :导航坐标系[东北天坐标系]
 */
void rotate(float* obj, float x, float y, float z)
{
	float rz[3][3] = {0};
	float ry[3][3] = {0};
	float rx[3][3] = {0};
  x = (float)(x *1.0f * 3.1415926f);
	y = (float)(y *1.0f * 3.1415926f);
	z = (float)(z *1.0f * 3.1415926f);
	
	//赋值rz
	rz[0][0] = cos(z); rz[0][1] = -sin(z); rz[0][2] = 0;
	rz[1][0] = sin(z); rz[1][1] = cos(z);  rz[1][2] = 0;
	rz[2][0] = 0;	     rz[2][1] = 0;       rz[2][2] = 1;
	
	//赋值ry
	ry[0][0] = 1; 	   ry[0][1] =0;        ry[0][2] = 0;
	ry[1][0] = 0;      ry[1][1] = cos(y);  ry[1][2] = -sin(y);
	ry[2][0] = 0;	     ry[2][1] = sin(y);  ry[2][2] = cos(y);
	
	///赋值rx
	rx[0][0] = cos(x); rx[0][1] = 0;       rx[0][2] = sin(x);
	rx[1][0] = 0; 	   rx[1][1] = 1;  	   rx[1][2] = 0;
	rx[2][0] = -sin(x);rx[2][1] = 0;       rx[2][2] = cos(x);
	
  matconv(matconv(matconv(obj,rz), ry), rx);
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
