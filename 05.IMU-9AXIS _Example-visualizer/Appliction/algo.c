/**
  *  _____  _____  _      __
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    algo.c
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
#include <stdlib.h>
#include "algo.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
#define M_PI	(3.14159265358979323846f)

/* Typedef ---------------------------------------------------------------------------------*/

/* Variables -------------------------------------------------------------------------------*/
quater_param_t Q_info = {1, 0, 0, 0};  // 四元数初始化
euler_param_t eulerAngle;              // 欧拉角

#if USER_MAHONY_FILTER_III
#define Kp      100.0f      //比例增益支配率(常量)
#define Ki      0.002f      //积分增益支配率
#define halfT1  0.001f      //采样周期的一半
#endif

/* Prototypes ------------------------------------------------------------------------------*/
static float invSqrt(float num);

/* Functions -------------------------------------------------------------------------------*/

//##1 ______
#if USER_MAHONY_FILTER_III
/**
  * @brief      
  * @param[in]  gx,gy,gz Unit:rad/s
  * @param[in]  ax,ay,az Unit:g
  * @param[in]  mx,my,mz 
  * @param[out]
  * @return
  * @details
  */
void algo_mahony_update(float gx, float gy, float gz, float ax, float ay, float az,float mx, float my, float mz)
{
  static float q0 = 1, q1 = 0, q2 = 0, q3 = 0;   //Quaternion
  static float g_exInt = 0, g_eyInt = 0, g_ezInt = 0;
	const float RAD_2_DEG = (180.f/3.14159265358979f);
	
  float norm;     //模
	float hx, hy, hz, bx, bz;
  float vx, vy, vz, wx, wy, wz;
  float ex, ey, ez;

	float q0q0 = q0*q0;
  float q0q1 = q0*q1;
  float q0q2 = q0*q2;
  float q0q3 = q0*q3;
  float q1q1 = q1*q1;
  float q1q2 = q1*q2;
  float q1q3 = q1*q3;
  float q2q2 = q2*q2;   
  float q2q3 = q2*q3;
  float q3q3 = q3*q3; 
	
  ax = ax / 9.80665f;
  ay = ay / 9.80665f;
  az = az / 9.80665f;

  #ifdef USER_SQRT
  norm = sqrt(ax * ax + ay * ay + az * az); //取模
  //向量化
  ax = ax / norm;
  ay = ay / norm;
  az = az / norm;
  #else
		norm = invSqrt(ax * ax + ay * ay + az * az);
		ax *= norm;
		ay *= norm;
		az *= norm; 
	#endif
	
	#if 1
  norm = invSqrt(mx*mx + my*my + mz*mz);          
  mx *= norm;
  my *= norm;
  mz *= norm;	
	
	// 地球磁场的参考方向
	hx = 2.0f * (mx * (0.5f - q2q2 - q3q3) + my * (q1q2 - q0q3) + mz * (q1q3 + q0q2));
	hy = 2.0f * (mx * (q1q2 + q0q3) + my * (0.5f - q1q1 - q3q3) + mz * (q2q3 - q0q1));
	bx = sqrt(hx * hx + hy * hy);
	bz = 2.0f * (mx * (q1q3 - q0q2) + my * (q2q3 + q0q1) + mz * (0.5f - q1q1 - q2q2));

	// 估计重力和磁场的方向
	vx = q1q3 - q0q2;
	vy = q0q1 + q2q3;
	vz = q0q0 - 0.5f + q3q3;
	wx = bx * (0.5f - q2q2 - q3q3) + bz * (q1q3 - q0q2);
	wy = bx * (q1q2 - q0q3) + bz * (q0q1 + q2q3);
	wz = bx * (q0q2 + q1q3) + bz * (0.5f - q1q1 - q2q2);
				
//  //估计方向的重力
//  vx = 2 * (q1q3 - q0q2);
//  vy = 2 * (q0q1 + q2q3);
//  vz = q0q0 - q1q1 - q2q2 + q3q3;
//  wx = 2*bx*(0.5 - q2q2 - q3q3) + 2*bz*(q1q3 - q0q2);
//  wy = 2*bx*(q1q2 - q0q3) + 2*bz*(q0q1 + q2q3);
//  wz = 2*bx*(q0q2 + q1q3) + 2*bz*(0.5 - q1q1 - q2q2); 
	
  //错误的领域和方向传感器测量参考方向几件的交叉乘积的总和
  ex = (ay*vz - az*vy) + (my*wz - mz*wy);
  ey = (az*vx - ax*vz) + (mz*wx - mx*wz);
  ez = (ax*vy - ay*vx) + (mx*wy - my*wx);
	#else
	//估计方向的重力
	vx = 2 * (q1 * q3 - q0 * q2);
	vy = 2 * (q0 * q1 + q2 * q3);
	vz = q0 * q0 - q1 * q1 - q2 * q2 + q3 * q3;

	//将vx,vy,vz与实际加速度计输出（位于机体系中）求向量积，即为误差修正量
	ex = (ay * vz - az * vy);
	ey = (az * vx - ax * vz);
	ez = (ax * vy - ay * vx);
	#endif
	
	if(ex != 0.0f && ey != 0.0f && ez != 0.0f){
		//积分误差比例积分增益
		g_exInt += ex * Ki;
		g_eyInt += ey * Ki;
		g_ezInt += ez * Ki;

		//调整后的陀螺仪测量(用叉积误差来做PI修正陀螺零偏)
		gx += Kp * ex + g_exInt;
		gy += Kp * ey + g_eyInt;
		gz += Kp * ez + g_ezInt;
	}

  //整合四元数率和正常化(四元数微分方程)
  q0 += (-q1 * gx - q2 * gy - q3 * gz) * halfT1;
  q1 += (q0 * gx + q2 * gz - q3 * gy) * halfT1;
  q2 += (q0 * gy - q1 * gz + q3 * gx) * halfT1;
  q3 += (q0 * gz + q1 * gy - q2 * gx) * halfT1;

  //正常化四元
	#ifdef USER_SQRT
  norm = sqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);
  q0 = q0 / norm;
  q1 = q1 / norm;
  q2 = q2 / norm;
  q3 = q3 / norm;
  #else
	norm = invSqrt(q0 * q0 + q1 * q1 + q2 * q2 + q3 * q3);
	q0 *= norm;
	q1 *= norm;
	q2 *= norm;
	q3 *= norm;
	#endif
	
  Q_info.q0 = q0;
  Q_info.q1 = q1;
  Q_info.q2 = q2;
  Q_info.q3 = q3; 
	
  eulerAngle.roll = asin(-2 * q1 * q3 + 2 * q0 * q2) * RAD_2_DEG;		// 绕X轴旋转
  eulerAngle.pitch = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2 * q2 + 1) * RAD_2_DEG;   // 绕Y轴旋转
  eulerAngle.yaw = atan2(2 * (q1 * q2 + q0 * q3), q0 * q0 + q1 * q1 - q2 * q2 - q3 * q3) * RAD_2_DEG;   // 绕Z轴旋转
  if(eulerAngle.yaw < 0) eulerAngle.yaw += 360.0f;  //将 -+180度  转成0-360度
	
  printf("{eulerAngle:%f,%f,%f}\n",eulerAngle.roll, eulerAngle.pitch,eulerAngle.yaw);  
}
#endif

/**
 * @brief Fast inverse square-root (求倒数平方根)
 *        See: http://en.wikipedia.org/wiki/Fast_inverse_square_root
 * @param
 * @retval
 */
static float invSqrt(float num)
{
  float halfx = 0.5f * num;
  float y = num;
  long i = *(long *)&y;
  i = 0x5f375a86 - (i >> 1);

  y = *(float *)&i;
  y = y * (1.5f - (halfx * y * y));

  return y;
}
