/**
  *  _____  _____  _      __ 
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    qmi8658.c
  * @author  by Tim
  * @brief   Main program body
  * @version 
  ******************************************************************************
  * @attention
  * 
	* 1. 使用4线SPI通信方式 时钟SLK-PA5; 片选线CSB-PA4; 接收数据MISO-PA6; 发送数据MOSI-PA7
	*
  * <h2><center>&copy; Copyright (c) 2021 「Thunder Studio」.
  * All rights reserved.</center></h2>
  *
  *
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
  ******************************************************************************	
  */

/* Includes --------------------------------------------------------------------------------*/
#include <math.h>
#include "qmi8658.h"
#include "delay.h"

/* Define ----------------------------------------------------------------------------------*/
#define Acc_Gain 			0.0001220f	 	//LSBa = 2*4 / 65535.0)
#define Gyro_Gain 		0.0609756f 		//(LSBg = 2000*2 / 65535)
#define Gyro_Gr 			0.0010641f	  //(3.1415 / 180 * LSBg)
#define G 						9.80665f			//m/s^2

/* Macro -----------------------------------------------------------------------------------*/
#define qmi8658_printf printf
/* Typedef ---------------------------------------------------------------------------------*/
struct Qmi8658Config qmi8658_config;
accGyroData_t algo_imu;
angle_T angledata = {0};
__IO uint32_t SPITimeout = SPIT_LONG_TIMEOUT;

/* Variables -------------------------------------------------------------------------------*/
unsigned short acc_lsb_div = 0;
unsigned short gyro_lsb_div = 0;
unsigned short ae_q_lsb_div = (1 << 14);
unsigned short ae_v_lsb_div = (1 << 10);
unsigned int imu_timestamp = 0;

/* Prototypes ------------------------------------------------------------------------------*/
uint16_t SPI_TIMEOUT_UserCallback(uint8_t errorCode);

/* Functions -------------------------------------------------------------------------------*/

/**
 * @brief 	spi 初始化
 * @param 	
 * @return 
 * @details 
 * @date 		2023.05.07
 */ 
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

/**
  * @brief      使用SPI1通信，发送一个u8字节   
  * @param[in]  none
  * @return     8位无符号整数 
  * @details  
  * @date 		2023.05.07
  */
u8 SPI_Qmi8658_SendByte(u8 byte)
{
	SPITimeout = SPIT_FLAG_TIMEOUT;

	/* 等待发送缓冲区为空，TXE事件 */
	while (SPI_I2S_GetFlagStatus(QMI8658_SPI, SPI_I2S_FLAG_TXE) == RESET)
	{
		if ((SPITimeout--) == 0)
			return SPI_TIMEOUT_UserCallback(0);
	}

	/* 写入数据寄存器，把要写入的数据写入发送缓冲区 */
	SPI_I2S_SendData(QMI8658_SPI, byte);

	SPITimeout = SPIT_FLAG_TIMEOUT;

	/* 等待接收缓冲区非空，RXNE事件 */
	while (SPI_I2S_GetFlagStatus(QMI8658_SPI, SPI_I2S_FLAG_RXNE) == RESET)
	{
		if ((SPITimeout--) == 0)
			return SPI_TIMEOUT_UserCallback(1);
	}

	/* 读取数据寄存器，获取接收缓冲区数据 */
	return SPI_I2S_ReceiveData(QMI8658_SPI);
}

/**
  * @brief      等待超时回调函数 
  * @param[in]  8位无符号整数 
  * @return   none
  * @details  
  * @date 		2023.05.07
  */
static uint16_t SPI_TIMEOUT_UserCallback(uint8_t errorCode)
{
	/* 等待超时后的处理,输出错误信息 */
	Qmi8658_ERROR("SPI 等待超时!errorCode = %d", errorCode);
	return 0;
}

/**
 * @brief 	spi1 写一个u8值到寄存器
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
unsigned char Qmi8658_write_reg(unsigned char reg, unsigned char value)
{
	u16 ret = 0;

	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // 将传感器片选引脚置低，选择该设备
	delay_us(100);
	SPI_Qmi8658_SendByte(reg);

	SPI_Qmi8658_SendByte(value);
	delay_us(100);
	GPIO_SetBits(GPIOA, GPIO_Pin_4); // 将传感器片选引脚置高，取消选择该设备
	return ret;
}

/**
 * @brief 	spi1 读一个u8值到寄存器
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
unsigned char Qmi8658_read_reg(unsigned char reg, unsigned char *pbuf, unsigned short len)
{
	unsigned char ret = 0;
	unsigned int i = 0;

	GPIO_ResetBits(GPIOA, GPIO_Pin_4); // 将传感器片选引脚置低，选择该设备
	delay_us(1);
	ret = SPI_Qmi8658_SendByte(reg | 0x80);

	for (i = 0; i < len; i++)
	{
		pbuf[i] = SPI_Qmi8658_SendByte(Dummy_Byte);
	}
	delay_us(1);
	GPIO_SetBits(GPIOA, GPIO_Pin_4); // 将传感器片选引脚置高，取消选择该设备
	return ret;
}

/**
 * @brief 	配置加速度计参数
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_config_acc(enum Qmi8658_AccRange range, enum Qmi8658_AccOdr odr, enum Qmi8658_LpfConfig lpfEnable, enum Qmi8658_StConfig stEnable)
{
	// Set the CTRL3 register to configure dynamic range and ODR
	unsigned char ctl_dada;
  // Store the scale factor for use when processing raw data
	switch (range)
	{
	case Qmi8658AccRange_2g:
		acc_lsb_div = (1 << 14);
		break;
	case Qmi8658AccRange_4g:
		acc_lsb_div = (1 << 13);
		break;
	case Qmi8658AccRange_8g:
		acc_lsb_div = (1 << 12);
		break;
	case Qmi8658AccRange_16g:
		acc_lsb_div = (1 << 11);
		break;
	default:
		range = Qmi8658AccRange_8g;
		acc_lsb_div = (1 << 12);
	}
	if (stEnable == Qmi8658St_Enable)
		ctl_dada = (unsigned char)range | (unsigned char)odr | 0x80;
	else
		ctl_dada = (unsigned char)range | (unsigned char)odr;

	Qmi8658_write_reg(Qmi8658Register_Ctrl2, ctl_dada);
	// set LPF & HPF
	Qmi8658_read_reg(Qmi8658Register_Ctrl5, &ctl_dada, 1);
	ctl_dada &= 0xf0;
	if (lpfEnable == Qmi8658Lpf_Enable)
	{
		ctl_dada |= A_LSP_MODE_3;
		ctl_dada |= 0x01;
	}
	else
	{
		ctl_dada &= ~0x01;
	}
	ctl_dada = 0x00;
	Qmi8658_write_reg(Qmi8658Register_Ctrl5, ctl_dada);
	// set LPF & HPF
}

/**
 * @brief 	配置陀螺仪参数
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_config_gyro(enum Qmi8658_GyrRange range, enum Qmi8658_GyrOdr odr, enum Qmi8658_LpfConfig lpfEnable, enum Qmi8658_StConfig stEnable)
{
	// Set the CTRL3 register to configure dynamic range and ODR
	unsigned char ctl_dada;
	// Store the scale factor for use when processing raw data
	switch (range)
	{
	case Qmi8658GyrRange_16dps:
		gyro_lsb_div = 2048;
		break;
	case Qmi8658GyrRange_32dps:
		gyro_lsb_div = 1024;
		break;
	case Qmi8658GyrRange_64dps:
		gyro_lsb_div = 512;
		break;
	case Qmi8658GyrRange_128dps:
		gyro_lsb_div = 256;
		break;
	case Qmi8658GyrRange_256dps:
		gyro_lsb_div = 128;
		break;
	case Qmi8658GyrRange_512dps:
		gyro_lsb_div = 64;
		break;
	case Qmi8658GyrRange_1024dps:
		gyro_lsb_div = 32;
		break;
	case Qmi8658GyrRange_2048dps:
		gyro_lsb_div = 16;
		break;
//	case Qmi8658GyrRange_4096dps:
//		gyro_lsb_div = 8;
//		break;
	default:
		range = Qmi8658GyrRange_512dps;
		gyro_lsb_div = 64;
		break;
	}

	if (stEnable == Qmi8658St_Enable)
		ctl_dada = (unsigned char)range | (unsigned char)odr | 0x80;
	else
		ctl_dada = (unsigned char)range | (unsigned char)odr;
	Qmi8658_write_reg(Qmi8658Register_Ctrl3, ctl_dada);

	// Conversion from degrees/s to rad/s if necessary
	// set LPF & HPF
	Qmi8658_read_reg(Qmi8658Register_Ctrl5, &ctl_dada, 1);
	ctl_dada &= 0x0f;
	if (lpfEnable == Qmi8658Lpf_Enable)
	{
		ctl_dada |= G_LSP_MODE_3;
		ctl_dada |= 0x10;
	}
	else
	{
		ctl_dada &= ~0x10;
	}
	ctl_dada = 0x00;
	Qmi8658_write_reg(Qmi8658Register_Ctrl5, ctl_dada);
	// set LPF & HPF
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_config_mag(enum Qmi8658_MagDev device, enum Qmi8658_MagOdr odr)
{
	Qmi8658_write_reg(Qmi8658Register_Ctrl4, device | odr);
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_config_ae(enum Qmi8658_AeOdr odr)
{
	// Qmi8658_config_acc(Qmi8658AccRange_8g, AccOdr_1000Hz, Lpf_Enable, St_Enable);
	// Qmi8658_config_gyro(Qmi8658GyrRange_2048dps, GyrOdr_1000Hz, Lpf_Enable, St_Enable);
	Qmi8658_config_acc(qmi8658_config.accRange, qmi8658_config.accOdr, Qmi8658Lpf_Enable, Qmi8658St_Disable);
	Qmi8658_config_gyro(qmi8658_config.gyrRange, qmi8658_config.gyrOdr, Qmi8658Lpf_Enable, Qmi8658St_Disable);
	Qmi8658_config_mag(qmi8658_config.magDev, qmi8658_config.magOdr);
	Qmi8658_write_reg(Qmi8658Register_Ctrl6, odr);
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
unsigned char Qmi8658_readStatusInt(void)
{
	unsigned char status[2];

	Qmi8658_read_reg(Qmi8658Register_StatusInt, status, sizeof(status));

	return status[0];
}
unsigned char Qmi8658_readStatus0(void)
{
	unsigned char status[2];

	Qmi8658_read_reg(Qmi8658Register_Status0, status, sizeof(status));

	return status[0];
}
unsigned char Qmi8658_readStatus1(void)
{
	unsigned char status;

	Qmi8658_read_reg(Qmi8658Register_Status1, &status, sizeof(status));

	return status;
}

/**
 * @brief 	读取传感器  温度
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
float Qmi8658_readTemp(void)
{
	unsigned char buf[2];
	short temp = 0;
	float temp_f = 0;

	Qmi8658_read_reg(Qmi8658Register_Tempearture_L, buf, 2);
	temp = ((short)buf[1] << 8) | buf[0];
	temp_f = (float)temp / 256.0f;

	return temp_f;
}

/**
 * @brief 	读取传加速度计数据
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_read_acc_xyz(float acc_xyz[3])
{
	unsigned char buf_reg[6];
	short raw_acc_xyz[3];

	Qmi8658_read_reg(Qmi8658Register_Ax_L, buf_reg, 6); // 0x19, 25
	raw_acc_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
	raw_acc_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
	raw_acc_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));

	acc_xyz[0] = (raw_acc_xyz[0] * ONE_G) / acc_lsb_div;
	acc_xyz[1] = (raw_acc_xyz[1] * ONE_G) / acc_lsb_div;
	acc_xyz[2] = (raw_acc_xyz[2] * ONE_G) / acc_lsb_div;
}

/**
 * @brief 	读取陀螺仪数据
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_read_gyro_xyz(float gyro_xyz[3])
{
	unsigned char buf_reg[6];
	short raw_gyro_xyz[3];

	Qmi8658_read_reg(Qmi8658Register_Gx_L, buf_reg, 6); // 0x1f, 31
	raw_gyro_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
	raw_gyro_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
	raw_gyro_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));

	gyro_xyz[0] = (raw_gyro_xyz[0] * 1.0f) / gyro_lsb_div;
	gyro_xyz[1] = (raw_gyro_xyz[1] * 1.0f) / gyro_lsb_div;
	gyro_xyz[2] = (raw_gyro_xyz[2] * 1.0f) / gyro_lsb_div;
}

/**
 * @brief 	读取传感器数据并做单位转换
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_read_xyz(float acc[3], float gyro[3], unsigned int *tim_count)
{
	unsigned char buf_reg[12];
	short raw_acc_xyz[3];
	short raw_gyro_xyz[3];
	//	float acc_t[3];
	//	float gyro_t[3];

	if (tim_count)
	{
		unsigned char buf[3];
		unsigned int timestamp;
		Qmi8658_read_reg(Qmi8658Register_Timestamp_L, buf, 3); 
		timestamp = (unsigned int)(((unsigned int)buf[2] << 16) | ((unsigned int)buf[1] << 8) | buf[0]);
		if (timestamp > imu_timestamp)
			imu_timestamp = timestamp;
		else
			imu_timestamp = (timestamp + 0x1000000 - imu_timestamp);

		*tim_count = imu_timestamp;
	}

	Qmi8658_read_reg(Qmi8658Register_Ax_L, buf_reg, 12); // 0x19, 25
	raw_acc_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
	raw_acc_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
	raw_acc_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));

	raw_gyro_xyz[0] = (short)((unsigned short)(buf_reg[7] << 8) | (buf_reg[6]));
	raw_gyro_xyz[1] = (short)((unsigned short)(buf_reg[9] << 8) | (buf_reg[8]));
	raw_gyro_xyz[2] = (short)((unsigned short)(buf_reg[11] << 8) | (buf_reg[10]));


#if defined(QMI8658_UINT_MG_DPS)
	// mg
	acc[AXIS_X] = (float)(raw_acc_xyz[AXIS_X] * 1000.0f) / acc_lsb_div;
	acc[AXIS_Y] = (float)(raw_acc_xyz[AXIS_Y] * 1000.0f) / acc_lsb_div;
	acc[AXIS_Z] = (float)(raw_acc_xyz[AXIS_Z] * 1000.0f) / acc_lsb_div;
#else
	// m/s2
	acc[AXIS_X] = (float)(raw_acc_xyz[AXIS_X] * ONE_G) / acc_lsb_div;
	acc[AXIS_Y] = (float)(raw_acc_xyz[AXIS_Y] * ONE_G) / acc_lsb_div;
	acc[AXIS_Z] = (float)(raw_acc_xyz[AXIS_Z] * ONE_G) / acc_lsb_div;
#endif
	//	acc[AXIS_X] = imu_map.sign[AXIS_X]*acc_t[imu_map.map[AXIS_X]];
	//	acc[AXIS_Y] = imu_map.sign[AXIS_Y]*acc_t[imu_map.map[AXIS_Y]];
	//	acc[AXIS_Z] = imu_map.sign[AXIS_Z]*acc_t[imu_map.map[AXIS_Z]];

#if defined(QMI8658_UINT_MG_DPS)
	// dps
	gyro[0] = (float)(raw_gyro_xyz[0] * 1.0f) / gyro_lsb_div;
	gyro[1] = (float)(raw_gyro_xyz[1] * 1.0f) / gyro_lsb_div;
	gyro[2] = (float)(raw_gyro_xyz[2] * 1.0f) / gyro_lsb_div;
#else
	// rad/s
	gyro[AXIS_X] = (float)(raw_gyro_xyz[AXIS_X] * 0.01745f) / gyro_lsb_div; // *pi/180
	gyro[AXIS_Y] = (float)(raw_gyro_xyz[AXIS_Y] * 0.01745f) / gyro_lsb_div;
	gyro[AXIS_Z] = (float)(raw_gyro_xyz[AXIS_Z] * 0.01745f) / gyro_lsb_div;
#endif
	//	gyro[AXIS_X] = imu_map.sign[AXIS_X]*gyro_t[imu_map.map[AXIS_X]];
	//	gyro[AXIS_Y] = imu_map.sign[AXIS_Y]*gyro_t[imu_map.map[AXIS_Y]];
	//	gyro[AXIS_Z] = imu_map.sign[AXIS_Z]*gyro_t[imu_map.map[AXIS_Z]];
}
void Qmi8658_read_xyz_raw(short raw_acc_xyz[3], short raw_gyro_xyz[3], unsigned int *tim_count)
{
	unsigned char buf_reg[12];

	if (tim_count)
	{
		unsigned char buf[3];
		unsigned int timestamp;
		Qmi8658_read_reg(Qmi8658Register_Timestamp_L, buf, 3); // 0x18	24
		timestamp = (unsigned int)(((unsigned int)buf[2] << 16) | ((unsigned int)buf[1] << 8) | buf[0]);
		if (timestamp > imu_timestamp)
			imu_timestamp = timestamp;
		else
			imu_timestamp = (timestamp + 0x1000000 - imu_timestamp);

		*tim_count = imu_timestamp;
	}
	if (raw_acc_xyz && raw_gyro_xyz)
	{
		Qmi8658_read_reg(Qmi8658Register_Ax_L, buf_reg, 12); // 0x19, 25
		raw_acc_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
		raw_acc_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
		raw_acc_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));
		raw_gyro_xyz[0] = (short)((unsigned short)(buf_reg[7] << 8) | (buf_reg[6]));
		raw_gyro_xyz[1] = (short)((unsigned short)(buf_reg[9] << 8) | (buf_reg[8]));
		raw_gyro_xyz[2] = (short)((unsigned short)(buf_reg[11] << 8) | (buf_reg[10]));
	}
	else if (raw_acc_xyz)
	{
		Qmi8658_read_reg(Qmi8658Register_Ax_L, buf_reg, 6); // 0x19, 25
		raw_acc_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
		raw_acc_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
		raw_acc_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));
	}
	else if (raw_gyro_xyz)
	{
		Qmi8658_read_reg(Qmi8658Register_Gx_L, buf_reg, 6); // 0x19, 25
		raw_gyro_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
		raw_gyro_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
		raw_gyro_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));
	}
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_read_ae(float quat[4], float velocity[3])
{
	unsigned char buf_reg[14];
	short raw_q_xyz[4];
	short raw_v_xyz[3];

	Qmi8658_read_reg(Qmi8658Register_Q1_L, buf_reg, 14);
	raw_q_xyz[0] = (short)((unsigned short)(buf_reg[1] << 8) | (buf_reg[0]));
	raw_q_xyz[1] = (short)((unsigned short)(buf_reg[3] << 8) | (buf_reg[2]));
	raw_q_xyz[2] = (short)((unsigned short)(buf_reg[5] << 8) | (buf_reg[4]));
	raw_q_xyz[3] = (short)((unsigned short)(buf_reg[7] << 8) | (buf_reg[6]));

	raw_v_xyz[1] = (short)((unsigned short)(buf_reg[9] << 8) | (buf_reg[8]));
	raw_v_xyz[2] = (short)((unsigned short)(buf_reg[11] << 8) | (buf_reg[10]));
	raw_v_xyz[2] = (short)((unsigned short)(buf_reg[13] << 8) | (buf_reg[12]));

	quat[0] = (float)(raw_q_xyz[0] * 1.0f) / ae_q_lsb_div;
	quat[1] = (float)(raw_q_xyz[1] * 1.0f) / ae_q_lsb_div;
	quat[2] = (float)(raw_q_xyz[2] * 1.0f) / ae_q_lsb_div;
	quat[3] = (float)(raw_q_xyz[3] * 1.0f) / ae_q_lsb_div;

	velocity[0] = (float)(raw_v_xyz[0] * 1.0f) / ae_v_lsb_div;
	velocity[1] = (float)(raw_v_xyz[1] * 1.0f) / ae_v_lsb_div;
	velocity[2] = (float)(raw_v_xyz[2] * 1.0f) / ae_v_lsb_div;
}

/**
 * @brief 	唤醒motion
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_enableWakeOnMotion(enum Qmi8658_Interrupt int_set, enum Qmi8658_WakeOnMotionThreshold threshold, unsigned char blankingTime)
{
	unsigned char cal1_1_reg = (unsigned char)threshold;
	unsigned char cal1_2_reg = (unsigned char)int_set | (blankingTime & 0x3F);
	unsigned char status1 = 0;
	int count = 0;

	Qmi8658_write_reg(Qmi8658Register_Ctrl7, QMI8658_CTRL7_DISABLE_ALL);
	Qmi8658_config_acc(Qmi8658AccRange_8g, Qmi8658AccOdr_LowPower_21Hz, Qmi8658Lpf_Disable, Qmi8658St_Disable);

	Qmi8658_write_reg(Qmi8658Register_Cal1_L, cal1_1_reg);
	Qmi8658_write_reg(Qmi8658Register_Cal1_H, cal1_2_reg);
	// ctrl9 wom setting
	Qmi8658_write_reg(Qmi8658Register_Ctrl9, Qmi8658_Ctrl9_Cmd_WoM_Setting);
	while (((status1 & QMI8658_STATUS1_CMD_DONE) == 0) && (count++ < 200))
	{
		delay_ms(2);
		Qmi8658_read_reg(Qmi8658Register_Status1, &status1, sizeof(status1));
	}
	// ctrl9 wom setting
	Qmi8658_write_reg(Qmi8658Register_Ctrl7, QMI8658_CTRL7_ACC_ENABLE);
}

/**
 * @brief 	禁止motion
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_disableWakeOnMotion(void)
{
	unsigned char status1 = 0;
	int count = 0;

	Qmi8658_write_reg(Qmi8658Register_Ctrl7, QMI8658_CTRL7_DISABLE_ALL);
	Qmi8658_write_reg(Qmi8658Register_Cal1_L, 0);
	Qmi8658_write_reg(Qmi8658Register_Cal1_H, 0);

	Qmi8658_write_reg(Qmi8658Register_Ctrl9, Qmi8658_Ctrl9_Cmd_WoM_Setting);
	while (((status1 & QMI8658_STATUS1_CMD_DONE) == 0) && (count++ < 200))
	{
		delay_ms(2);
		Qmi8658_read_reg(Qmi8658Register_Status1, &status1, sizeof(status1));
	}
}


/**
 * @brief 	使能传感器
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_enableSensors(unsigned char enableFlags)
{
	if (enableFlags & QMI8658_CONFIG_AE_ENABLE)
	{
		enableFlags |= QMI8658_CTRL7_ACC_ENABLE | QMI8658_CTRL7_GYR_ENABLE;
	}

	Qmi8658_write_reg(Qmi8658Register_Ctrl7, enableFlags | 0x80);
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 * @date 2023.05.07
 */
void Qmi8658_Config_apply(struct Qmi8658Config const *config)
{
	unsigned char fisSensors = config->inputSelection;

	if (fisSensors & QMI8658_CONFIG_AE_ENABLE)
	{
		Qmi8658_config_ae(config->aeOdr);
	}
	else
	{
		if (config->inputSelection & QMI8658_CONFIG_ACC_ENABLE)
		{
			Qmi8658_config_acc(config->accRange, config->accOdr, Qmi8658Lpf_Disable, Qmi8658St_Disable);
		}
		if (config->inputSelection & QMI8658_CONFIG_GYR_ENABLE)
		{
			Qmi8658_config_gyro(config->gyrRange, config->gyrOdr, Qmi8658Lpf_Disable, Qmi8658St_Disable);
		}
	}

	if (config->inputSelection & QMI8658_CONFIG_MAG_ENABLE)
	{
		Qmi8658_config_mag(config->magDev, config->magOdr);
	}
#if defined(QMI8658_USE_FIFO)
	 Qmi8658_config_fifo(Qmi8658_Fifo_WmkHalf,Qmi8658_Fifo_64,Qmi8658_Fifo_Stream);
#endif
	Qmi8658_enableSensors(fisSensors);
}

/**
 * @brief
 * @param  
 * @retval 
 */
void Qmi8658_soft_reset(void)
{
	unsigned char reset_done = 0x00;
	int retry = 0;

	Qmi8658_write_reg(Qmi8658Register_Reset, 0xb0);
	delay_ms(10);	
}

/**
 * @brief 初始化QMI8658
 * @param 	
 * @return 
 * @details 
 * @date 2023.08.07   
 * @date 2023.08.24 增加 Qmi8658_soft_reset()
 */
unsigned char Qmi8658_init(void)
{
	unsigned char qmi8658_chip_id = 0x00;
	unsigned char qmi8658_revision_id = 0x00;
	unsigned char iCount = 0;

	while ((qmi8658_chip_id == 0x00) && (iCount < 2))
	{
		Qmi8658_read_reg(Qmi8658Register_WhoAmI, &qmi8658_chip_id, 1);
		if (qmi8658_chip_id == 0x05)
			break;
		iCount++;
	}

	Qmi8658_read_reg(Qmi8658Register_Revision, &qmi8658_revision_id, 1);

	if (qmi8658_chip_id == 0x05)
	{
		Qmi8658_soft_reset();
		Qmi8658_write_reg(Qmi8658Register_Ctrl1, 0x60|QMI8658_INT2_ENABLE|QMI8658_INT1_ENABLE);
		qmi8658_config.inputSelection = QMI8658_CONFIG_ACCGYR_ENABLE; // QMI8658_CONFIG_ACCGYR_ENABLE;
		qmi8658_config.accRange = Qmi8658AccRange_2g;
		qmi8658_config.accOdr = Qmi8658AccOdr_500Hz;
		qmi8658_config.gyrRange = Qmi8658GyrRange_64dps; // Qmi8658GyrRange_2048dps   Qmi8658GyrRange_1024dps
		qmi8658_config.gyrOdr = Qmi8658GyrOdr_500Hz;
		qmi8658_config.magOdr = Qmi8658MagOdr_125Hz;
		qmi8658_config.magDev = MagDev_AKM09918;
		qmi8658_config.aeOdr = Qmi8658AeOdr_128Hz;

		Qmi8658_Config_apply(&qmi8658_config);

		Qmi8658_write_reg(Qmi8658Register_Ctrl5, 0x55);

		if (1)
		{
			unsigned char read_data = 0x00;
			unsigned char firmware[3] = {0x00};
			Qmi8658_read_reg(Qmi8658Register_Ctrl1, &read_data, 1);
			qmi8658_printf("Qmi8658Register_Ctrl1=0x%x \n", read_data);
			Qmi8658_read_reg(Qmi8658Register_Ctrl2, &read_data, 1);
			qmi8658_printf("Qmi8658Register_Ctrl2=0x%x \n", read_data);
			Qmi8658_read_reg(Qmi8658Register_Ctrl3, &read_data, 1);
			qmi8658_printf("Qmi8658Register_Ctrl3=0x%x \n", read_data);
			Qmi8658_read_reg(Qmi8658Register_Ctrl4, &read_data, 1);
			qmi8658_printf("Qmi8658Register_Ctrl4=0x%x \n", read_data);
			Qmi8658_read_reg(Qmi8658Register_Ctrl5, &read_data, 1);
			qmi8658_printf("ACC_x=0x%x \n", read_data);qmi8658_printf("ACC_x=0x%x \n", read_data);//qmi8658_printf("Qmi8658Register_Ctrl5=0x%x \n", read_data);
			Qmi8658_read_reg(Qmi8658Register_Ctrl6, &read_data, 1);
			qmi8658_printf("Qmi8658Register_Ctrl6=0x%x \n", read_data);
			Qmi8658_read_reg(Qmi8658Register_Ctrl7, &read_data, 1);
			qmi8658_printf("Qmi8658Register_Ctrl7=0x%x \n", read_data);

			Qmi8658_read_reg(0x49, firmware, 3);
			qmi8658_printf("Qmi8658_firmware =0x%x 0x%x 0x%x\n", firmware[0], firmware[1], firmware[2]);
		}
		//		Qmi8658_set_layout(2);
		return 1;
	}
	else
	{
		qmi8658_printf("Qmi8658_init fail\n");
		qmi8658_chip_id = 0;
		return 0;
	}
	 return qmi8658_chip_id;
}

/**
 * @brief 初始化QMI8658
 * @param 	
 * @return 
 * @details 
 * @date 2023.08.07   
 * @date 2023.08.24 增加 Qmi8658_soft_reset()
 */
void Prepare_Data(void)
{
	// 原始值转为m/s^2
	algo_imu.acc[0] = (float)algo_imu.acc[0] * Acc_Gain * G;
	algo_imu.acc[1] = (float)algo_imu.acc[1] * Acc_Gain * G;
	algo_imu.acc[2] = (float)algo_imu.acc[2] * Acc_Gain * G;

	// 原始值转为 rad/s
	algo_imu.gyr[0] = (float)algo_imu.gyr[0] * Gyro_Gr;
	algo_imu.gyr[1] = (float)algo_imu.gyr[1] * Gyro_Gr;
	algo_imu.gyr[2] = (float)algo_imu.gyr[2] * Gyro_Gr;
}

/**
  * @brief      
  * @param[in]  
  * @param[out]  x y z 三轴角度
  * @return     
  * @details  
  * @date 2023.08.07   
  */
void Process_data(angle_T *data)
{
	float tanalpha = 0, tanbeta = 0, tangamma = 0;

	tanalpha = (float)algo_imu.acc[0] / sqrt(((float)algo_imu.acc[1] * (float)algo_imu.acc[1] + (float)algo_imu.acc[2] * (float)algo_imu.acc[2]));

	data->anglex = (float)atan(tanalpha) * 57.3;

	tanbeta = (float)algo_imu.acc[1] / sqrt(((float)algo_imu.acc[0] * (float)algo_imu.acc[0] + (float)algo_imu.acc[2] * (float)algo_imu.acc[2]));

	data->angley = (float)atan(tanbeta) * 57.3;

	tangamma = (float)algo_imu.acc[2] / sqrt(((float)algo_imu.acc[0] * (float)algo_imu.acc[0] + (float)algo_imu.acc[1] * (float)algo_imu.acc[1]));

	data->anglez = (float)atan(tangamma) * 57.3;

	printf("{anglex :%f}\n", data->anglex);

	printf("{angley :%f}\n", data->angley);

	printf("{anglez :%f}\n", data->anglez);
}


#if defined(QMI8658_USE_FIFO)
/**
 * @brief 
 * @param 	
 * @return 
 * @details 
 * @date 2023.08.07   
 */
unsigned short Qmi8658_config_fifo(enum Qmi8658_FifoWmkLevel watermark, enum Qmi8658_FifoSize size, enum Qmi8658_FifoMode mode)
{
	unsigned short fifoSize = 0;
	unsigned short watermarkLevel = 0;
	unsigned char status1 = 0x00;
	unsigned short count = 0;

	qmi8658_config.fifo_ctrl = (uint8_t)watermark | (uint8_t)size | (uint8_t)mode;
	// ctrl9 fifo reset
	Qmi8658_write_reg(Qmi8658Register_Ctrl9, Qmi8658_Ctrl9_Cmd_Rst_Fifo);
	while (((status1 & QMI8658_STATUS1_CMD_DONE) == 0) && (count++ < 200))
	{
		delay_ms(2);
		Qmi8658_read_reg(Qmi8658Register_Status1, &status1, sizeof(status1));
	}
	// ctrl9 fifo reset
	Qmi8658_write_reg(Qmi8658Register_FifoCtrl, qmi8658_config.fifo_ctrl);

	switch (size)
	{
	case Qmi8658_Fifo_16:
		fifoSize = 16;
		break;
	case Qmi8658_Fifo_32:
		fifoSize = 32;
		break;
	case Qmi8658_Fifo_64:
		fifoSize = 64;
		break;
	case Qmi8658_Fifo_128:
		fifoSize = 128;
		break;
	}
	switch (watermark)
	{
	case Qmi8658_Fifo_WmkEmpty:
		watermarkLevel = 0;
		break;
	case Qmi8658_Fifo_WmkOneQuarter:
		watermarkLevel = fifoSize / 4;
		break;
	case Qmi8658_Fifo_WmkHalf:
		watermarkLevel = fifoSize / 2;
		break;
	case Qmi8658_Fifo_WmkThreeQuarters:
		watermarkLevel = (fifoSize * 3) / 4;
		break;
	}
	Qmi8658_write_reg(Qmi8658Register_FifoWmkTh, (unsigned char)watermarkLevel / 2);

	if (mode == Qmi8658_Fifo_Bypass)
		return 0;
	else
		return watermarkLevel;
}

/**
 * @brief 
 * @param 	
 * @return 
 * @details 
 * @date 2023.08.07   
 */
unsigned short Qmi8658_read_fifo(unsigned char *data)
{
	unsigned char fifo_status[2] = {0, 0};
	unsigned char status1 = 0;
	unsigned short fifo_bytes = 0;
	unsigned short fifo_level = 0;
	unsigned short count;
	// unsigned short i;

	status1 = 0;
	Qmi8658_write_reg(Qmi8658Register_Ctrl9, Qmi8658_Ctrl9_Cmd_Req_Fifo);
	while (((status1 & QMI8658_STATUS1_CMD_DONE) == 0) && (count++ < 200))
	{
		Qmi8658_read_reg(Qmi8658Register_FifoCount, fifo_status, 2);
		fifo_bytes = (unsigned short)(((fifo_status[1] & 0x03) << 8) | fifo_status[0]);
		fifo_level = fifo_bytes / 12; // two sensor
		Qmi8658_read_reg(Qmi8658Register_Status1, &status1, 1);
		delay_ms(2);
	}
	if (fifo_level > 0)
	{
#if 0
		for(i=1; i<fifo_level; i++)
		{
			Qmi8658_read_reg(Qmi8658Register_FifoData, data+i*12, 12);
		}
#else
		Qmi8658_read_reg(Qmi8658Register_FifoData, data, 12 * fifo_level);
#endif
		Qmi8658_write_reg(Qmi8658Register_FifoCtrl, qmi8658_config.fifo_ctrl);
	}
	return fifo_level;
}

#endif
