/**
  *  _____  _____  _      __ 
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    qmc5883.c
  * @author  by Tim
  * @brief   Main program body
  * @version 
  ******************************************************************************
  * @attention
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
#include <stdbool.h>
#include "driver_i2c.h"

#include "qmc5883.h"

/* Define ----------------------------------------------------------------------------------*/ 
#define fabs(x)                    (x < 0 ? -x : x)

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/* Variables -------------------------------------------------------------------------------*/
/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 */
uint8_t QMC5883L_ReadReg(uint8_t Reg)
{
	uint8_t RegVal = 0;

	i2c2_read_reg(NULL,QMC5883L_ADDR_READ, Reg,  &RegVal, 1);
	
	return RegVal;
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 */
uint8_t QMC5883L_ReadMultReg(uint8_t Slave_add, uint8_t Reg_add, uint8_t *reg_dat, uint8_t len)
{
	unsigned char ret=0;
	
	i2c2_read_reg(NULL,QMC5883L_ADDR_READ, Reg_add,  reg_dat, 1);
	
	return ret;
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 */
void QMC5883L_WriteReg(uint8_t Reg,uint8_t Val)
{
	i2c2_write_reg(NULL,QMC5883L_ADDR_WRITE, Reg, &Val,1);
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 */
bool QMC5883L_CheckChip(void)
{
	uint8_t ChipID=0;    
	
	for (uint8_t j = 0; j < 3; j++) {		
		ChipID = QMC5883L_ReadReg(QMC5883L_ADDR_CHIPID);
	}
	
	if(ChipID == QMC5883L_CHIPID_VALUE)
	{
		printf("QMC5883L初始化成功，ID:0x%X\r\n", ChipID);
		return true;
	}
	else	
	{
		printf("QMC5883L初始化失败，无效的ID:0x%X\r\n", ChipID);
		return false;
	}
}


/**
 * @brief 	QMC5883 Init Config
 * @param 	
 * @return 
 * @details RNG 量程越大，精度也就越低
 */
uint8_t QMC5883L_InitConfig(void)
{
	uint8_t Temp;
	
	if(QMC5883L_CheckChip())
	{
			//OSR = 512;RNG = 8G(0x1d RNG=8G);ODR=200Hz;MODE:待机模式
			QMC5883L_WriteReg(QMC5883L_ADDR_CFGA, QMC5883L_CFGA_VALUE_CONTINUE);
			QMC5883L_WriteReg(QMC5883L_ADDR_CFGC ,QMC5883L_CFGC_VALUE);
			QMC5883L_WriteReg(QMC5883L_ADDR_CFGD ,QMC5883L_CFGD_VALUE);
			QMC5883L_WriteReg(QMC5883L_ADDR_PERIORC ,QMC5883L_PERIORC_VALUE);
			
			if(QMC5883L_ReadReg(QMC5883L_ADDR_CFGA) != QMC5883L_CFGA_VALUE_STANDBY)
			{
					return false;
			}
	}
	
	return true;
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 */
uint8_t QMC5883L_GetData(short Magnet[3])
{
	uint8_t Buff[6], i;
	uint8_t Temp;

	int16_t MagnetRawAd[3];

	Temp = QMC5883L_ReadReg(0x06);

	if(Temp == 0)
	{
		return 0;
	}
	
	Buff[0] = QMC5883L_ReadReg(QMC5883L_ADDR_XOUTL);
	Buff[1] = QMC5883L_ReadReg(QMC5883L_ADDR_XOUTH);
	Buff[2] = QMC5883L_ReadReg(QMC5883L_ADDR_YOUTL);
	Buff[3] = QMC5883L_ReadReg(QMC5883L_ADDR_YOUTH);	
	Buff[4] = QMC5883L_ReadReg(QMC5883L_ADDR_ZOUTL);
	Buff[5] = QMC5883L_ReadReg(QMC5883L_ADDR_ZOUTH);	
	printf("Xl=%d, Xh=%d, Yl=%d, Yh=%d, Zl=%d, Zh=%d \r\n",Buff[0],Buff[1],Buff[2],Buff[3],Buff[4],Buff[5]);
	
	MagnetRawAd[0] = (int16_t)((Buff[1] << 8) | Buff[0]);
	MagnetRawAd[1] = (int16_t)((Buff[3] << 8) | Buff[2]);
	MagnetRawAd[2] = (int16_t)((Buff[5] << 8) | Buff[4]);
	
	#if 0
	MagnetRawAd[0] = ((int16_t)QMC5883L_ReadReg(QMC5883L_ADDR_XOUTH)<<8) | QMC5883L_ReadReg(QMC5883L_ADDR_XOUTL);
	MagnetRawAd[1] = ((int16_t)QMC5883L_ReadReg(QMC5883L_ADDR_YOUTH)<<8) | QMC5883L_ReadReg(QMC5883L_ADDR_YOUTL);
	MagnetRawAd[2] = ((int16_t)QMC5883L_ReadReg(QMC5883L_ADDR_ZOUTH)<<8) | QMC5883L_ReadReg(QMC5883L_ADDR_ZOUTL);
	#endif
	
	return 1;
}


void QMC5883L_ConvertrawData(void)
{
	int16_t mxyz[10][3] = {0};
	int32_t avermxyz[3]={0};
	uint8_t buffer[6]={0};
	static float  magGaussData[3] = {0.0};
	static uint8_t cnt=0;
	
	buffer[0] = QMC5883L_ReadReg(QMC5883L_ADDR_XOUTL);
	buffer[1] = QMC5883L_ReadReg(QMC5883L_ADDR_XOUTH);
	buffer[2] = QMC5883L_ReadReg(QMC5883L_ADDR_YOUTL);
	buffer[3] = QMC5883L_ReadReg(QMC5883L_ADDR_YOUTH);	
	buffer[4] = QMC5883L_ReadReg(QMC5883L_ADDR_ZOUTL);
	buffer[5] = QMC5883L_ReadReg(QMC5883L_ADDR_ZOUTH);	
	printf("Xl=%d,Xh=%d,Yl=%d,Yh=%d,Zl=%d,Zh=%d\r\n",buffer[0],buffer[1],buffer[2],buffer[3],buffer[4],buffer[5]);
	
	mxyz[cnt][0] = (int16_t)(buffer[1] << 8 | buffer[0]);	
	mxyz[cnt][1] = (int16_t)(buffer[3] << 8 | buffer[2]);			
	mxyz[cnt][2] = (int16_t)(buffer[5] << 8 | buffer[4]); 
	cnt++;
	
	if(cnt>=10)
	{
		cnt=0;
		for(uint8_t i=0,j=0;i<3;i++)
		{
			for(j=0;j<10;j++)
			{
				avermxyz[i]+=mxyz[j][i];
			}
			avermxyz[i]=avermxyz[i]/10;
		}
		printf("average original data :x=%d,y=%d,z=%d\r\n",avermxyz[0],avermxyz[1],avermxyz[2]);
	
		for(uint8_t k=0;k<3;k++)
		{   
			magGaussData[k]=magGaussData[k]-32768; //32768:Null Field Output
			magGaussData[k]=avermxyz[k]/3000;      //3000:sensitivity, 3000 counts/G
		}
	
		printf("convert the raw data :x=%f,y=%f,z=%f\r\n",magGaussData[0],magGaussData[1],magGaussData[2]);
		printf("\r\n");
	}
	
  HAL_Delay(500);
}


	