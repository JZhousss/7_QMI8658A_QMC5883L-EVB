/**
  *
  ******************************************************************************
  * @file    driver_usart.c
  * @author  Tim
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 ¡¸Thunder Studio¡¹.
	* All rights reserved.</center></h2>

  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL   ¡¸Thunder Studio¡¹ BE LIABLE FOR ANY
  * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  */

#ifndef __DRIVER_USART_H
#define __DRIVER_USART_H
/* Includes --------------------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Define ----------------------------------------------------------------------------------*/
#define USART_1                 USART1
#define USART1_TX_PIN           GPIO_PIN_9
#define USART1_RX_PIN           GPIO_PIN_10
#define USART1_PORT             GPIOA
#define USART1_GPIO_CLK_EN()    __HAL_RCC_GPIOA_CLK_ENABLE()
#define USART1_CLK_EN()         __HAL_RCC_USART1_CLK_ENABLE()
#define USART1_CLK_DIS()        __HAL_RCC_USART1_CLK_DISABLE()

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/* Variables -------------------------------------------------------------------------------*/
extern UART_HandleTypeDef husart;

/* Prototypes ------------------------------------------------------------------------------*/

/* Functions -------------------------------------------------------------------------------*/
extern void MX_USART1_UART_Init(uint32_t baudrate);
extern void MX_USART2_UART_Init(uint32_t baudrate);
extern __INLINE uint8_t Serial_RecvByte( void );
extern __INLINE void Serial_SendByte( uint8_t sendByte );
extern __INLINE uint32_t Serial_SendData( uint8_t *sendData, uint16_t lens, uint32_t timuout );
extern __INLINE uint32_t Serial_RecvData( uint8_t *recvData, uint16_t lens, uint32_t timeout );
#endif
