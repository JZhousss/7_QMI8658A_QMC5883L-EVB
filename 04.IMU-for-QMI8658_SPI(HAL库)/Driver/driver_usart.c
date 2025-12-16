/**
  *
  ******************************************************************************
  * @file    driver_usart.c
  * @author  Tim
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 「Thunder Studio」.
	* All rights reserved.</center></h2>

  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL   「Thunder Studio」 BE LIABLE FOR ANY
  * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  */

/* Includes --------------------------------------------------------------------------------*/
#include <stdio.h>
#include "main.h"
#include "driver_usart.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/* Variables -------------------------------------------------------------------------------*/
UART_HandleTypeDef husart;

/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/

/*
 *  函数名：void UsartInit(uint32_t baudrate)
 *  输入参数：baudrate-串口波特率
 *  输出参数：无
 *  返回值：无
 *  函数作用：初始化USART的波特率，收发选择，有效数据位等
*/
void MX_USART1_UART_Init(uint32_t baudrate)
{
    husart.Instance         = USART1;                  // 选择USART1
    husart.Init.BaudRate    = baudrate;                // 配置波特率
    husart.Init.WordLength  = USART_WORDLENGTH_8B;     // 配置数据有效位为8bit
    husart.Init.StopBits    = USART_STOPBITS_1;        // 配置一位停止位
    husart.Init.Parity      = USART_PARITY_NONE;       // 不设校验位
    husart.Init.Mode        = USART_MODE_TX_RX;        // 可收可发
    husart.Init.HwFlowCtl   = UART_HWCONTROL_NONE;
    
    // 使用库函数初始化USART1的参数
    if (HAL_UART_Init(&husart) != HAL_OK)
    {
        Error_Handler(__FILE__, __LINE__);
    }
}

/**
 * @brief   :
 * @param   :  
 * @retva   : 
 */
void MX_USART2_UART_Init(uint32_t baudrate)
{
  husart.Instance = USART2;
  husart.Init.BaudRate = baudrate;
  husart.Init.WordLength = UART_WORDLENGTH_8B;
  husart.Init.StopBits = UART_STOPBITS_1;
  husart.Init.Parity = UART_PARITY_NONE;
  husart.Init.Mode = UART_MODE_TX_RX;
  husart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  husart.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&husart) != HAL_OK)
  {
    Error_Handler(__FILE__, __LINE__);
  }
}

/*
 *  函数名：void HAL_USART_MspInit(USART_HandleTypeDef* husart)
 *  输入参数：husart-USART句柄
 *  输出参数：无
 *  返回值：无
 *  函数作用：使能USART1的时钟，使能引脚时钟，并配置引脚的复用功能
*/
void HAL_UART_MspInit(UART_HandleTypeDef* husart)
{
    // 定义GPIO结构体对象
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    if(husart->Instance==USART_1)
    {
        // 使能USART1的时钟
        USART1_CLK_EN();
        
        // 使能USART1的输入输出引脚的时钟
        USART1_GPIO_CLK_EN();
        /**USART1 GPIO Configuration   
        PA9      ------> USART1_TX
        PA10     ------> USART1_RX
        */
        GPIO_InitStruct.Pin = USART1_TX_PIN;            // 选择USART1的TX引脚
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;         // 配置为复用推挽功能
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;   // 引脚翻转速率快
        HAL_GPIO_Init(USART1_PORT, &GPIO_InitStruct);   // 初始化TX引脚

        GPIO_InitStruct.Pin = USART1_RX_PIN;            // 选择RX引脚
        GPIO_InitStruct.Mode = GPIO_MODE_AF_INPUT;      // 配置为输入
        HAL_GPIO_Init(USART1_PORT, &GPIO_InitStruct);   // 初始化RX引脚
    }

		if (husart->Instance == USART2)
		{
			/* USART2 clock enable */
			__HAL_RCC_USART2_CLK_ENABLE();

			__HAL_RCC_GPIOA_CLK_ENABLE();
			/**USART2 GPIO Configuration
			PA2     ------> USART2_TX
			PA3     ------> USART2_RX
			*/
			GPIO_InitStruct.Pin = GPIO_PIN_2;
			GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
			GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
			HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

			GPIO_InitStruct.Pin = GPIO_PIN_3;
			GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
			GPIO_InitStruct.Pull = GPIO_NOPULL;
			HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		}
}

/*
 *  函数名：void HAL_USART_MspDeInit(USART_HandleTypeDef* husart)
 *  输入参数：husart-USART句柄
 *  输出参数：无
 *  返回值：无
 *  函数作用：失能USART1的时钟，失能引脚时钟，并将RX/TX引脚配置为默认状态
*/
void HAL_UART_MspDeInit(UART_HandleTypeDef* husart)
{
    if(husart->Instance==USART_1)
    {
        USART1_CLK_DIS();

        /**USART1 GPIO Configuration    
        PA9      ------> USART1_TX
        PA10     ------> USART1_RX
        */
        HAL_GPIO_DeInit(USART1_PORT, USART1_TX_PIN | USART1_RX_PIN);
    }
		
		if (husart->Instance == USART2)
		{
			/* Peripheral clock disable */
			__HAL_RCC_USART2_CLK_DISABLE();

			/**USART2 GPIO Configuration
			PA2     ------> USART2_TX
			PA3     ------> USART2_RX
			*/
			HAL_GPIO_DeInit(GPIOA, GPIO_PIN_2 | GPIO_PIN_3);
		}
} 

/**
  * @brief   Serial_SendByte.
  * @param  None
  * @retval None
	* @note   
  */
__INLINE void Serial_SendByte( uint8_t sendByte )
{
	HAL_UART_Transmit(&husart, &sendByte, 1, 100);
}

/**
  * @brief   Serial_RecvByte.
  * @param  None
  * @retval None
	* @note   
  */
__INLINE uint8_t Serial_RecvByte( void )
{
  uint8_t recvByte = 0;
	HAL_UART_Receive(&husart, &recvByte, 1, 100);
  return recvByte;
}

/**
  * @brief  Serial Send Data.
  * @param  None
  * @retval None
	* @note   
  */
__INLINE uint32_t Serial_SendData( uint8_t *sendData, uint16_t lens, uint32_t timuout )
{
  return HAL_UART_Transmit(&husart, sendData, lens, timuout);
}

/**
 *  @brief  Serial Recv Data
 */
__INLINE uint32_t Serial_RecvData( uint8_t *recvData, uint16_t lens, uint32_t timeout )
{
  return HAL_UART_Receive(&husart, recvData, lens, timeout);
}

#if 1
/**
 * @brief		写字符文件函数
 * @param  	param1:	输出的字符
 *					param2:	文件指针
 * @retval  输出字符的ASCII码
 */
int fputc(int ch, FILE *f)
{
	HAL_UART_Transmit(&husart, (uint8_t*)&ch, 1, 10);
	return ch;
}

/**
 * @brief		读字符文件函数
 * @param  	param1:	文件指针
 * @retval  读取字符的ASCII码
 */
int fgetc(FILE *f)
{
    uint8_t ch = 0;
    HAL_UART_Receive(&husart, (uint8_t*)&ch, 1, 10);
    return (int)ch;
}


/*
 * 添加如下代码，则不需要在工程设置中勾选Use MicroLIB
*/

#pragma import(__use_no_semihosting)
 
struct __FILE
{
	int a;
};
 
FILE __stdout;
FILE __stdin;
void _sys_exit(int x)
{
	
}
#endif
