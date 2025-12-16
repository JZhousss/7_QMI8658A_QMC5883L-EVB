/**
  *
  ******************************************************************************
  * @file    driver_timer.c
  * @author  Tim
  * @brief   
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
#include "main.h"
#include "driver_timer.h"

/* Define ----------------------------------------------------------------------------------*/

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
static TIM_HandleTypeDef htim_timer2;

TimHandle_st hTimer2 = {
  .handle            = &htim_timer2,
  .tickEventCallback = NULL,
};

/* Variables -------------------------------------------------------------------------------*/
/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/

/**
 * @brief		初始化定时器
 * @param  
 * @retval 
 */
void timer_init( pFunc event)
{
  hTimer2.tickEventCallback = event;
  Timer_Config((72-1), 0);
}

/**
 * @brief		
 * @param  
 * @retval 
 */
void Timer_Config(uint32_t prescaler, uint32_t period)
{
	TIM_ClockConfigTypeDef sClockSourceConfig = {0};

	// 定时器基本功能配置
	htim_timer2.Instance               = TIM2;                             // 使用定时器2
	htim_timer2.Init.Prescaler         = prescaler;                        // 预分频系数PSC=72-1(范围：0~0xFFFF)
	// 72MHz经过72分频后,定时器时钟为1MHz,即定时器计数1次的时间，刚好为1us
	htim_timer2.Init.CounterMode       = TIM_COUNTERMODE_UP;               // 向上计数
	htim_timer2.Init.Period            = period;                           // 自动装载器ARR的值(范围：0~0xFFFF)
	htim_timer2.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;           // 时钟分频(与输入采样相关)
	//htim_timer2.Init.RepetitionCounter = 0;                              // 重复计数器值,仅存在于高级定时器
	htim_timer2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;   // 不自动重新装载

	if (HAL_TIM_Base_Init(&htim_timer2) != HAL_OK)    
	{
		Error_Handler(__FILE__, __LINE__);
	}

	// 定时器时钟源选择
	sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;    // 选用内部时钟作为定时器时钟源
	if (HAL_TIM_ConfigClockSource(&htim_timer2, &sClockSourceConfig) != HAL_OK)
	{
		Error_Handler(__FILE__, __LINE__);
	}
}

/**
 * @brief		使能TIM时钟
 * @param  
 * @retval 
 */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim_timer2)
{
	if(htim_timer2->Instance==TIM2) 
    {
		__HAL_RCC_TIM2_CLK_ENABLE();  // 使能TIM2的时钟
	}
}

/**
 * @brief		定时器实现的延时函数
 * @param  
 * @retval 
 * @note		延时时间为t us，为了缩短时间，函数体使用寄存器操作
 */
void us_timer_delay(uint16_t t)
{
	uint16_t counter = 0;
	
	__HAL_TIM_SET_AUTORELOAD(&htim_timer2, t);		     // 设置定时器自动加载值
	__HAL_TIM_SET_COUNTER(&htim_timer2, counter);       // 设置定时器初始值
	HAL_TIM_Base_Start(&htim_timer2);                   // 启动定时器
	while(counter != t)                          // 直到定时器计数从0计数到t结束循环,刚好t us
	{
	counter = __HAL_TIM_GET_COUNTER(&htim_timer2);  // 获取定时器当前计数
	}
	HAL_TIM_Base_Stop(&htim_timer2);                    // 停止定时器
}


/**
 * @brief		定时器实现的延时函数，延时时间为t ms
 * @param   t-延时时间ms 范围-0~65535ms
 * @retval 
 */
void ms_timer_delay(uint16_t t)
{
	int i = 0;
	
	for(; i<t; i++)
	{
		us_timer_delay(1000);
	}
}


void TIM2_IRQHandler(void)
{
    hTimer2.tickEventCallback();
}



