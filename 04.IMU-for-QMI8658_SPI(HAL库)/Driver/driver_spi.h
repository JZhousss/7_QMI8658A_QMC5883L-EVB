/**
  *
  ******************************************************************************
  * @file    driver_spi.c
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
	
#ifndef __DRIVER_SPI_H
#define __DRIVER_SPI_H

#include "stm32f1xx_hal.h"

/************************* SPI 硬件相关定义 *************************/
#define SPIx                             SPI1
#define SPIx_CLK_ENABLE()                __HAL_RCC_SPI1_CLK_ENABLE()       
#define SPIx_SCK_GPIO_CLK_ENABLE()       __HAL_RCC_GPIOB_CLK_ENABLE()
#define SPIx_MISO_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOB_CLK_ENABLE() 
#define SPIx_MOSI_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOB_CLK_ENABLE() 
#define SPIx_CS_GPIO_CLK_ENABLE()        __HAL_RCC_GPIOA_CLK_ENABLE() 

#define SPIx_FORCE_RESET()               __HAL_RCC_SPI1_FORCE_RESET()
#define SPIx_RELEASE_RESET()             __HAL_RCC_SPI1_RELEASE_RESET()

#define SPIx_SCK_PIN                     GPIO_PIN_5
#define SPIx_SCK_GPIO_PORT               GPIOA

#define SPIx_MISO_PIN                    GPIO_PIN_6
#define SPIx_MISO_GPIO_PORT              GPIOA

#define SPIx_MOSI_PIN                    GPIO_PIN_7
#define SPIx_MOSI_GPIO_PORT              GPIOA

#define SPIx_CS_PIN                       GPIO_PIN_4               
#define SPIx_CS_GPIO_PORT                 GPIOA  
                                  
/************************* SPI 硬件相关定义结束 *************************/
/*
 *  函数名：void SPI_Init(void)
 *  输入参数：
 *  输出参数：无
 *  返回值：无
 *  函数作用：初始化SPI
*/
extern void SPI_Init(void);

/*
 *  函数名：uint8_t SPI_RWOneByte(uint8_t pdata)
 *  输入参数：pdata -> 要写的数据
 *  输出参数：
 *  返回值：读到的数据
 *  函数作用：SPI读写一个字节
*/
extern uint8_t SPI_RWOneByte(uint8_t pdata);

/*
 *  函数名：void SPI_WriteBytes(uint8_t *pdata, uint16_t sz)
 *  输入参数：pdata -> 要写的数据指针; sz->要写的字节个数
 *  输出参数：无
 *  返回值：无
 *  函数作用：SPI发送一个字节
*/
extern void SPI_WriteBytes(uint8_t *pdata, uint16_t sz);

/*
 *  函数名：void SPI_ReadBytes(uint8_t *pdata, uint16_t sz)
 *  输入参数：pdata -> 要读的数据指针; sz -> 要读的数据个数
 *  输出参数：
 *  返回值：
 *  函数作用：SPI读N个字节
*/
extern void SPI_ReadBytes(uint8_t *pdata, uint16_t sz);

extern int spi1_register_read(unsigned char regAddr, unsigned char *data, unsigned int len);
extern int spi1_register_write(unsigned char reg, unsigned char val, unsigned int len);

#endif  //__DRIVER_SPI_H
