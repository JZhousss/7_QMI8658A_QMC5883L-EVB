#include "QMI8658_spi.h"
#include "qmi8658.h"
#include "delay.h"
static __IO uint32_t SPITimeout = SPIT_LONG_TIMEOUT;
//static uint16_t SPI_TIMEOUT_UserCallback(uint8_t errorCode);

/******************************************************************************
 * @file    SPI_Init_Qmi8658
 * @author  ming
 * @date    2023.05.07
 * @brief   spi 初始化
 ******************************************************************************/
void SPI_Init_Qmi8658(void)
{
	SPI_InitTypeDef SPI_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;

	/* 使能 Qmi8658_SPI 及GPIO 时钟 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE); // 启用GPIOA和SPI1的时钟

	/*!< SPI_Qmi8658_SPI 时钟使能 */
	QMI8658_SPI_CLK_INIT(QMI8658_SPI_CLK, ENABLE);

	/*!< 配置 SPI_QMI8658_SPI 引脚: SCK */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/*!< 配置 SPI_QMI8658_SPI 引脚: MISO */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/*!< 配置 SPI_QMI8658_SPI 引脚: MOSI */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/*!< 配置 SPI_QMI8658_SPI 引脚: CS */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* 停止信号 QMI8658: CS引脚高电平*/
	GPIO_SetBits(GPIOA, GPIO_Pin_4);

	/* QMI8658_SPI 模式配置 */
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;//SPI_CPOL_High;
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitStructure.SPI_CRCPolynomial = 7;
	SPI_Init(SPI1, &SPI_InitStructure);

	/* 使能 QMI8658_SPI  */
	SPI_Cmd(QMI8658_SPI, ENABLE);
}

/******************************************************************************
 * @file    qst_imu_spi_write_bytes
 * @author  ming
 * @date    2023.05.07
 * @brief   spi 写寄存器
 ******************************************************************************/
//u16 qst_imu_spi_write_bytes(unsigned char reg, unsigned char *pbuf, unsigned short len)
//{
//	u16 ret = 0;
//	u8 i = 0;

//	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // 将LSM6DS3TR传感器片选引脚置低，选择该设备
//	delay_us(100);
//	ret = SPI_Qmi8658_SendByte(reg);

//	for (i = 0; i < len; i++)
//	{
//		SPI_Qmi8658_SendByte(*pbuf++);
//	}
//	delay_us(100);
//	GPIO_SetBits(GPIOA, GPIO_Pin_4); // 将LSM6DS3TR传感器片选引脚置高，取消选择该设备
//	return ret;
//}
/*******************************************************************************
 * @file    SPI_Init_Qmi8658SPI_Qmi8658_SendHalfWord
 * @author  ming
 * @date    2023.05.07
 * @brief   Sends a Half Word through the SPI interface and return the
 *                  Half Word received from the SPI bus.
 * @Input   Half Word to send.
 * @Return  The value of the received Half Word.
 *******************************************************************************/
//u16 SPI_Qmi8658_SendHalfWord(u16 HalfWord)
//{

//	SPITimeout = SPIT_FLAG_TIMEOUT;

//	while (SPI_I2S_GetFlagStatus(QMI8658_SPI, SPI_I2S_FLAG_TXE) == RESET)
//	{
//		if ((SPITimeout--) == 0)
//			return SPI_TIMEOUT_UserCallback(2);
//	}

//	SPI_I2S_SendData(QMI8658_SPI, HalfWord);

//	SPITimeout = SPIT_FLAG_TIMEOUT;

//	while (SPI_I2S_GetFlagStatus(QMI8658_SPI, SPI_I2S_FLAG_RXNE) == RESET)
//	{
//		if ((SPITimeout--) == 0)
//			return SPI_TIMEOUT_UserCallback(3);
//	}

//	return SPI_I2S_ReceiveData(QMI8658_SPI);
//}

