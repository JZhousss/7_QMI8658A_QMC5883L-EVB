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
	
#include "main.h"
#include "driver_spi.h"

/*
 * 定义全局变量
*/
SPI_HandleTypeDef hspi;

#define SPI_CS_H  HAL_GPIO_WritePin(SPIx_CS_GPIO_PORT, SPIx_CS_PIN,GPIO_PIN_SET);
#define SPI_CS_L  HAL_GPIO_WritePin(SPIx_CS_GPIO_PORT, SPIx_CS_PIN,GPIO_PIN_RESET);
#define SPI_IMU_TIMEOUT  1000

/*
 *  函数名：void SPI_Init(void)
 *  输入参数：
 *  输出参数：无
 *  返回值：无
 *  函数作用：初始化SPI
*/
void SPI_Init(void)
{
  hspi.Instance               = SPIx;
  hspi.Init.Mode              = SPI_MODE_MASTER;	        // 设置SPI模式(主机模式)
  hspi.Init.Direction         = SPI_DIRECTION_2LINES;       // 设置SPI工作方式(全双工)
  hspi.Init.DataSize          = SPI_DATASIZE_8BIT;          // 设置数据格式(8bit长度)
  hspi.Init.CLKPolarity       = SPI_POLARITY_LOW;           // 设置时钟极性(CPOL=0)
  hspi.Init.CLKPhase          = SPI_PHASE_1EDGE;            // 设置时钟相位(CPHA=0)
  hspi.Init.NSS               = SPI_NSS_SOFT;	            // 设置片选方式(软件片选,自定义GPIO)
  hspi.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;   // 设置SPI时钟波特率分频(16分频,SPI1:72/16=4.5MHz)
  hspi.Init.FirstBit          = SPI_FIRSTBIT_MSB;           // 设置大小端模式(MSB,高位在前)
  hspi.Init.TIMode            = SPI_TIMODE_DISABLE;         // 设置帧格式(关闭TI模式)
  hspi.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE; // 设置CRC校验(关闭CRC校验)
  hspi.Init.CRCPolynomial     = 7;                          // 设置CRC校验多项式(范围:1~65535)

  if(HAL_SPI_Init(&hspi) != HAL_OK)
  {
      Error_Handler(__FILE__, __LINE__);
  }      
  
  __HAL_SPI_ENABLE(&hspi); 
}

/*
 *  函数名：void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
 *  输入参数：hspi-SPI句柄
 *  输出参数：无
 *  返回值：无
 *  函数作用：使能SPI的时钟，使能引脚时钟，并配置引脚的复用功能
*/
void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
    GPIO_InitTypeDef  GPIO_InitStruct;

    if(hspi->Instance==SPIx)
    {
		SPIx_SCK_GPIO_CLK_ENABLE(); // SPI相关引脚时钟使能
		SPIx_MISO_GPIO_CLK_ENABLE();
		SPIx_MOSI_GPIO_CLK_ENABLE();
		SPIx_CS_GPIO_CLK_ENABLE();
		
		SPIx_CLK_ENABLE(); // SPI时钟使能
			
		__HAL_RCC_GPIOA_CLK_ENABLE();
			
//		__HAL_AFIO_REMAP_SPI1_ENABLE(); // SPI重映时钟使能
//		__HAL_AFIO_REMAP_SWJ_NOJTAG();  // PB3/PB4默认功能为JTAG功能，需要关闭
		
		GPIO_InitStruct.Pin       = SPIx_SCK_PIN | SPIx_MOSI_PIN | SPIx_MISO_PIN;
		GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_MEDIUM;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
//		HAL_GPIO_Init(SPIx_MOSI_GPIO_PORT, &GPIO_InitStruct); // 设置SCK MOSI为复用输出功能
		
//		GPIO_InitStruct.Pin       = SPIx_MISO_PIN;
//		GPIO_InitStruct.Mode      = GPIO_MODE_AF_INPUT;
//		GPIO_InitStruct.Pull      = GPIO_NOPULL;
//		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_MEDIUM;
//		HAL_GPIO_Init(SPIx_MISO_GPIO_PORT, &GPIO_InitStruct); // 设置SCK MOSI为复用输入功能
		
		GPIO_InitStruct.Pin       = SPIx_CS_PIN;
		GPIO_InitStruct.Mode      = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull      = GPIO_NOPULL;
		GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(SPIx_CS_GPIO_PORT, &GPIO_InitStruct);   // 设置CS为输出
		
		HAL_GPIO_WritePin(SPIx_CS_GPIO_PORT, SPIx_CS_PIN, GPIO_PIN_RESET);
	}
}

void HAL_SPI_MspDeInit(SPI_HandleTypeDef* spiHandle)
{

  if(spiHandle->Instance==SPI1)
  {
  /* USER CODE BEGIN SPI1_MspDeInit 0 */

  /* USER CODE END SPI1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_SPI1_CLK_DISABLE();

    HAL_GPIO_DeInit(GPIOA, SPIx_SCK_PIN|SPIx_MOSI_PIN|SPIx_MISO_PIN);

  /* USER CODE BEGIN SPI1_MspDeInit 1 */

  /* USER CODE END SPI1_MspDeInit 1 */
  }
}

/*
 *  函数名：void SPI_WriteBytes(uint8_t *pdata, uint16_t sz)
 *  输入参数：pdata -> 要写的数据指针; sz->要写的字节个数
 *  输出参数：无
 *  返回值：无
 *  函数作用：SPI发送N个字节
*/
void SPI_WriteBytes(uint8_t *pdata, uint16_t sz)
{
    HAL_SPI_Transmit(&hspi, pdata, sz, 20);
}

/*
 *  函数名：uint8_t SPI_RWOneByte(uint8_t pdata)
 *  输入参数：pdata -> 要写的数据
 *  输出参数：
 *  返回值：读到的数据
 *  函数作用：SPI读写一个字节
*/
uint8_t SPI_RWOneByte(uint8_t pdata)
{
    uint8_t temp = 0;
    
    HAL_SPI_TransmitReceive(&hspi, &pdata, &temp, 1, 20);
    
    return temp;
}

/*
 *  函数名：void SPI_ReadBytes(uint8_t *pdata, uint16_t sz)
 *  输入参数：pdata -> 要读的数据指针; sz -> 要读的数据个数
 *  输出参数：
 *  返回值：
 *  函数作用：SPI读N个字节
*/
void SPI_ReadBytes(uint8_t *pdata, uint16_t sz)
{
    HAL_SPI_Receive(&hspi, pdata, sz, 20);
}

static uint8_t tx_buff[14];

int spi1_register_read(unsigned char regAddr, unsigned char *data, unsigned int len)
{
  uint8_t tx=0, rx=0;
	
  SPI_CS_L;
  tx = regAddr | 0x80;
  tx_buff[0] = tx;
  HAL_SPI_TransmitReceive(&hspi, &tx, &rx, 1, SPI_IMU_TIMEOUT);
  HAL_SPI_TransmitReceive(&hspi, tx_buff, data, len, SPI_IMU_TIMEOUT);
	
  SPI_CS_H;
  return 0;
}


int spi1_register_write(unsigned char reg, unsigned char val, unsigned int len)
{
    uint8_t tx=0, rx=0;
	
    SPI_CS_L;
    tx = reg & 0x7F;
    HAL_SPI_TransmitReceive(&hspi, &tx, &rx, 1, SPI_IMU_TIMEOUT);
    tx = val;
    HAL_SPI_TransmitReceive(&hspi, &tx, &rx, 1, SPI_IMU_TIMEOUT);
    SPI_CS_H;

    return 0;	
}

