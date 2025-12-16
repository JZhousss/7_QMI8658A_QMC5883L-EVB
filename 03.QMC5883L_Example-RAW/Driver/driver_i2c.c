/**
  *
  ******************************************************************************
  * @file    driver_i2c.c
  * @author  Tim
  * @brief   
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 「Thunder Studio」.
	* All rights reserved.</center></h2>

  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL  「Thunder Studio」 BE LIABLE FOR ANY
  * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  */
	
#include <stdio.h>
#include "main.h"
#include "driver_i2c.h"
#include "driver_usart.h"

I2C_HandleTypeDef  hi2c1; 
I2C_HandleTypeDef  hi2c2; 

/**
 * @brief		void MX_I2C1_Init(void)		
 * @details	初始化I2C速率和地址格式
 * @param  
 * @retval 
 */
void MX_I2C1_Init(void)
{
	hi2c1.Instance             = I2C_1;

	hi2c1.Init.ClockSpeed      = I2C1_ClockSpeed;          // 设置SCL时钟频率(最高400000)
	hi2c1.Init.DutyCycle       = I2C_DUTYCYCLE_2;          // 设置I2C的SCL时钟的占空比(都可以)
	hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;  // 设置广播呼叫模式(关闭) 
	hi2c1.Init.NoStretchMode   = I2C_NOSTRETCH_DISABLE;    // 设置禁止时钟延长模式(关闭) 
	hi2c1.Init.AddressingMode  = I2C_ADDRESSINGMODE_7BIT;  // 设置I2C寻址长度模式(通常7bit)
	hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;  // 是否使用两个STM32的设备地址(关闭) 
	hi2c1.Init.OwnAddress1     = 0x00;                     // STM32的设备地址1(支持7bit或10bit)
	hi2c1.Init.OwnAddress2     = 0;                        // STM32的设备地址2(只支持7bit)

	if(HAL_I2C_Init(&hi2c1) != HAL_OK)
	{
		Error_Handler(__FILE__, __LINE__);
	}
}

/**
 * @brief		void MX_I2C1_Init(void)		
 * @details	初始化I2C速率和地址格式
 * @param  
 * @retval 
 */
void MX_I2C2_Init(void)
{
	hi2c2.Instance             = I2C_2;

	hi2c2.Init.ClockSpeed      = I2C2_ClockSpeed;          // 设置SCL时钟频率(最高400000)
	hi2c2.Init.DutyCycle       = I2C_DUTYCYCLE_2;          // 设置I2C的SCL时钟的占空比(都可以)
	hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;  // 设置广播呼叫模式(关闭) 
	hi2c2.Init.NoStretchMode   = I2C_NOSTRETCH_DISABLE;    // 设置禁止时钟延长模式(关闭) 
	hi2c2.Init.AddressingMode  = I2C_ADDRESSINGMODE_7BIT;  // 设置I2C寻址长度模式(通常7bit)
	hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;  // 是否使用两个STM32的设备地址(关闭) 
	hi2c2.Init.OwnAddress1     = 0x00;                     // STM32的设备地址1(支持7bit或10bit)
	hi2c2.Init.OwnAddress2     = 0;                        // STM32的设备地址2(只支持7bit)

	if(HAL_I2C_Init(&hi2c2) != HAL_OK)
	{
		Error_Handler(__FILE__, __LINE__);
	}
}

/**
 * @brief		void HAL_I2C_MspInit(I2C_HandleTypeDef *hi2c1)		
 * @details	使能I2C的时钟，使能引脚时钟，并配置引脚的复用功能
 * @param		hi2c1		I2C句柄
 * @retval 
 */
void HAL_I2C_MspInit(I2C_HandleTypeDef *hi2c)
{  
    GPIO_InitTypeDef  GPIO_InitStruct;

    if(hi2c->Instance==I2C_1)
    {
			I2C1_CLK_EN();   
			SCL1_PIN_CLK_EN();
			SDA1_PIN_CLK_EN();

			GPIO_InitStruct.Pin       = SCL1_PIN;
			GPIO_InitStruct.Mode      = GPIO_MODE_AF_OD;
			GPIO_InitStruct.Pull      = GPIO_NOPULL;
			GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;

			HAL_GPIO_Init(SCL1_PORT, &GPIO_InitStruct);

			GPIO_InitStruct.Pin = SDA1_PIN;   
			HAL_GPIO_Init(SDA1_PORT, &GPIO_InitStruct);

			I2C1_FORCE_RESET();   // 强制复位
			I2C1_RELEASE_RESET(); // 释放复位
	}
		
    if(hi2c->Instance==I2C_2)
    {
		I2C2_CLK_EN();   
		SCL2_PIN_CLK_EN();
		SDA2_PIN_CLK_EN();

		GPIO_InitStruct.Pin       = SCL2_PIN;
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_OD;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;

		HAL_GPIO_Init(SCL2_PORT, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = SDA2_PIN;   
		HAL_GPIO_Init(SDA2_PORT, &GPIO_InitStruct);

		I2C2_FORCE_RESET();   // 强制复位
		I2C2_RELEASE_RESET(); // 释放复位
	}
}


/**
  * @brief  i2c1_read_reg.
  * @param  
  * @retval 
  */
int i2c1_read_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len)
{
  int32_t ret;
  ret = HAL_I2C_Mem_Read(&hi2c1, slaveaddr, reg, 1, data, len, 1000);	
  return ret;
}

/**
  * @brief  i2c1_write_reg.
  * @param  
  * @retval 
  */
int i2c1_write_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len)
{
  int32_t ret;
  ret = HAL_I2C_Mem_Write(&hi2c1, slaveaddr, reg, 1, data, len, 1000);	 
  return ret;
}

/**
  * @brief  i2c2_read_reg.
  * @param  
  * @retval 
  */
int i2c2_read_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len)
{
  int32_t ret;
  ret = HAL_I2C_Mem_Read(&hi2c2, slaveaddr, reg, 1, data, len, 1000);	
  return ret;
}

/**
  * @brief  i2c2_write_reg.
  * @param  
  * @retval 
  */
int i2c2_write_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len)
{
  int32_t ret;
  ret = HAL_I2C_Mem_Write(&hi2c2, slaveaddr, reg, 1, data, len, 1000);	 
  return ret;
}
