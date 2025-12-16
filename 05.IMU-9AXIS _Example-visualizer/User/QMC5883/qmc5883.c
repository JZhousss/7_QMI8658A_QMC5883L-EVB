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
#include <math.h>
#include <stdlib.h> 
#include "driver_i2c.h"
#include "arm_math.h"
#include "qmc5883.h"
#include "Calibration.h"

/* Define ----------------------------------------------------------------------------------*/ 
#define fabs(x)                    (x < 0 ? -x : x)
#ifndef abs
#define Abs(a)                     ((a) > 0 ? (a) : -(a)) /*!< Absolute value */
#endif
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
MagnetAngle_t MagnetAngle_Angle;

extern accGyro_AHRSData_t imu_ahrsdata;
extern qmi8658_cali g_cali;

/* Variables -------------------------------------------------------------------------------*/
float mx,	my,	mz;
float mx_offset,	my_offset,	mz_offset;		/*!< 地磁偏移变量 */
float mx_k,	my_k,	mz_k;     /*!< 地磁标度系数变量 */

unsigned char  QMC5883_Calculate_Flag = 2;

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

	i2c1_read_reg(NULL,QMC5883L_ADDR_READ, Reg,  &RegVal, 1);
	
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
	
	i2c1_read_reg(NULL,QMC5883L_ADDR_READ, Reg_add,  reg_dat, 1);
	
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
	i2c1_write_reg(NULL,QMC5883L_ADDR_WRITE, Reg, &Val,1);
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
	uint8_t Buff[6];
	uint8_t Temp;

	short MagnetRawAd[3];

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
	//printf("Xl=%d, Xh=%d, Yl=%d, Yh=%d, Zl=%d, Zh=%d \r\n",Buff[0],Buff[1],Buff[2],Buff[3],Buff[4],Buff[5]);
	
	MagnetRawAd[AXIS_X] = -(short)((Buff[1] << 8) | Buff[0]);
	MagnetRawAd[AXIS_Y] = (short)((Buff[3] << 8) | Buff[2]);
	MagnetRawAd[AXIS_Z] = (short)((Buff[5] << 8) | Buff[4]);

	if(	QMC5883_Calculate_Flag==1)
	{
		mx=(MagnetRawAd[AXIS_X]-mx_offset)/mx_k;
		my=(MagnetRawAd[AXIS_Y]-my_offset)/my_k;
		mz=(MagnetRawAd[AXIS_Z]-mz_offset)/mz_k;
		
		imu_ahrsdata.mag[0] = mx;
		imu_ahrsdata.mag[1] = my;
		imu_ahrsdata.mag[2] = mz;
		
		printf("mx=%f,my=%f,mz=%f \r\n",mx,my,mz);
	}
	else
	{
		mx=MagnetRawAd[AXIS_X];
		my=MagnetRawAd[AXIS_Y];
		mz=MagnetRawAd[AXIS_Z];
	}	
		
	return 1;
}

/**
 * @brief 	
 * @param 	
 * @return 
 * @details 
 */
void QMC5883L_RawDatatoMagangle(void)
{
	const float RAD_2_DEG = (180.f/3.14159265358979f);
	float magGauss_norm = 0;

	// 磁场强度
	magGauss_norm = sqrt(mx * mx + my * my + mz * mz);
	printf("magGauss_norm =%f\r\n",magGauss_norm);

	//方向角计算：方向角是X轴和Y轴读数的反正切 
	MagnetAngle_Angle.XY_Angle = (atan2((float)my,(float)mx) * RAD_2_DEG + 180);  
	MagnetAngle_Angle.XZ_Angle = (atan2((float)mz,(float)mx) * RAD_2_DEG + 180);
	MagnetAngle_Angle.YZ_Angle = (atan2((float)mz,(float)my) * RAD_2_DEG + 180);		

	printf("Angle data :XY_Angle=%f,XZ_Angle=%f,YZ_Angle=%f\r\n",MagnetAngle_Angle.XY_Angle, MagnetAngle_Angle.XZ_Angle,MagnetAngle_Angle.YZ_Angle);
}


//椭球校准
float x_sum=0,    xx_sum=0,   xxx_sum=0,  yyyy_sum=0,
			y_sum=0,    yy_sum=0,   xxy_sum=0,  zzzz_sum=0,
			z_sum=0,    zz_sum=0,   xxz_sum=0,  xxyy_sum=0,
									xy_sum=0,   xyy_sum=0,  xxzz_sum=0,
									xz_sum=0,   xzz_sum=0,  yyzz_sum=0,
									yz_sum=0,   yyy_sum=0,
															yyz_sum=0,
															yzz_sum=0,
															zzz_sum=0;
float  x_avr=0,    xx_avr=0,   xxx_avr=0,  yyyy_avr=0,
			 y_avr=0,    yy_avr=0,   xxy_avr=0,  zzzz_avr=0,
			 z_avr=0,    zz_avr=0,   xxz_avr=0,  xxyy_avr=0,
								  	xy_avr=0,  xyy_avr=0,  xxzz_avr=0,
									 xz_avr=0,   xzz_avr=0,  yyzz_avr=0,
									 yz_avr=0,   yyy_avr=0,
															 yyz_avr=0,
															 yzz_avr=0,
															 zzz_avr=0;

/**
 * @brief   :椭球拟合
 * @param   :  
 * @retva   : 
 */
void QMC5883L_Calculate(void)
{
	static float n=0;
	float tempmx_k,tempmy_k,tempmz_k;
	
	if(QMC5883_Calculate_Flag==2)//各次累加和统计
	{
		n++;
		x_sum+=mx; xx_sum+=(mx*mx); xxx_sum+=(mx*mx*mx); yyyy_sum+=(my*my*my*my);
		y_sum+=my; yy_sum+=(my*my); xxy_sum+=(mx*mx*my); zzzz_sum+=(mz*mz*mz*mz);
		z_sum+=mz; zz_sum+=(mz*mz); xxz_sum+=(mx*mx*mz); xxyy_sum+=(mx*mx*my*my);
		           xy_sum+=(mx*my); xyy_sum+=(mx*my*my); xxzz_sum+=(mx*mx*mz*mz);
		           xz_sum+=(mx*mz); xzz_sum+=(mx*mz*mz); yyzz_sum+=(my*my*mz*mz);
		           yz_sum+=(my*mz); yyy_sum+=(my*my*my);
		                            yyz_sum+=(my*my*mz);
		                            yzz_sum+=(my*mz*mz);
		                            zzz_sum+=(mz*mz*mz);
		
		if(n>10000){
			QMC5883_Calculate_Flag=3;
		}
	}
	else if(QMC5883_Calculate_Flag==3)
	{
		float                   A[36]   ,      A_inv [36];
		arm_matrix_instance_f32 A_matrix,      A_inv_matrix;
    float                   B[6];
    arm_matrix_instance_f32 B_matrix;
		float                   Par[6];//需要拟合的参数
		arm_matrix_instance_f32 Par_matrix;
		
		A_matrix.numRows=6;   A_inv_matrix.numRows=6;     B_matrix.numRows=6;   Par_matrix.numRows=6;
		A_matrix.numCols=6;   A_inv_matrix.numCols=6;     B_matrix.numCols=1;   Par_matrix.numCols=1;
		A_matrix.pData  =A;   A_inv_matrix.pData  =A_inv; B_matrix.pData  =B;   Par_matrix.pData  =Par;
		
		
		//各次均值统计
		x_avr=x_sum/n; xx_avr=xx_sum/n; xxx_avr=xxx_sum/n; yyyy_avr=yyyy_sum/n;
		y_avr=y_sum/n; yy_avr=yy_sum/n; xxy_avr=xxy_sum/n; zzzz_avr=zzzz_sum/n;
		z_avr=z_sum/n; zz_avr=zz_sum/n; xxz_avr=xxz_sum/n; xxyy_avr=xxyy_sum/n;
		               xy_avr=xy_sum/n; xyy_avr=xyy_sum/n; xxzz_avr=xxzz_sum/n;
		               xz_avr=xz_sum/n; xzz_avr=xzz_sum/n; yyzz_avr=yyzz_sum/n;
		               yz_avr=yz_sum/n; yyy_avr=yyy_sum/n;
		                                yyz_avr=yyz_sum/n;
		                                yzz_avr=yzz_sum/n;
		                                zzz_avr=zzz_sum/n;
		
		//系数矩阵赋值
		A[0 ]=yyyy_avr;A[1 ]=yyzz_avr;A[2 ]=xyy_avr;A[3 ]=yyy_avr;A[4 ]=yyz_avr; A[5 ]=yy_avr;
		A[6 ]=yyzz_avr;A[7 ]=zzzz_avr;A[8 ]=xzz_avr;A[9 ]=yzz_avr;A[10]=zzz_avr; A[11]=zz_avr;
		A[12]=xyy_avr ;A[13]=xzz_avr ;A[14]=xx_avr ;A[15]=xy_avr ;A[16]=xz_avr ; A[17]=x_avr ;
		A[18]=yyy_avr ;A[19]=yzz_avr ;A[20]=xy_avr ;A[21]=yy_avr ;A[22]=yz_avr ; A[23]=y_avr ;
		A[24]=yyz_avr ;A[25]=zzz_avr ;A[26]=xz_avr ;A[27]=yz_avr ;A[28]=zz_avr ; A[29]=z_avr ;
		A[30]=yy_avr  ;A[31]=zz_avr  ;A[32]=x_avr  ;A[33]=y_avr  ;A[34]=z_avr  ; A[35]=1     ;
		//非齐次列向量赋值
		B[0]=-xxyy_avr;
    B[1]=-xxzz_avr;
    B[2]=-xxx_avr ;
    B[3]=-xxy_avr ;
    B[4]=-xxz_avr ;
    B[5]=-xx_avr  ;
		//系数矩阵求逆
		arm_mat_inverse_f32(&A_matrix,&A_inv_matrix);
		//解方程组得出拟合参数
		arm_mat_mult_f32(&A_inv_matrix,&B_matrix,&Par_matrix);
		//计算椭球参数
		mx_offset=(-Par[2]/2.0f);             //拟合出的x轴中心坐标
    my_offset=(-Par[3]/(2.0f*Par[0]));    //拟合出的y轴中心坐标
    mz_offset=(-Par[4]/(2.0f*Par[1]));    //拟合出的z轴中心坐标
		printf("mx_offset=%f,my_offset=%f,mz_offset=%f \r\n",mx_offset,my_offset,mz_offset);

		g_cali.mag_bias[0] = mx_offset;
		g_cali.mag_bias[1] = my_offset;
		g_cali.mag_bias[2] = mz_offset;
		
		mx_k= sqrtf(mx_offset*mx_offset + Par[0]*my_offset*my_offset + Par[1]*mz_offset*mz_offset - Par[5]);  //拟合出的x方向上的轴半径
		my_k= mx_k/sqrt(Par[0]);                                                                              //拟合出的y方向上的轴半径
		mz_k= mx_k/sqrt(Par[1]);                                                                              //拟合出的z方向上的轴半径
		printf("mx_k=%f,my_k=%f,mz=%f \r\n",mx_k,my_k,mz_k);
		
		tempmx_k = Abs(mx_k);
		tempmy_k = Abs(my_k);
		tempmz_k = Abs(mz_k);
		if((tempmx_k>0)&&(tempmy_k>0)&&(tempmz_k>0))
		{
			QMC5883_Calculate_Flag=1;
			printf(">>>>>>>>>>> \r\n");
		}
	}		
}

	