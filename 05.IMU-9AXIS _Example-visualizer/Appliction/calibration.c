/**
  *  _____  _____  _      __
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    Calibration.c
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
#include "Calibration.h"
#include "main.h"
#include "math.h"

#include "qmi8658.h"
#include "qmc5883.h"
#include "algo.h"
#include "guitdk.h"

#include "log.h"
/* Define ----------------------------------------------------------------------------------*/
#define LIMIT( x,min,max ) ( ((x) < (min)) ? (min) : ( ((x) > (max))? (max) : (x) ) )

#ifndef abs
  #define QFABS(a)                        ((a) > 0 ? (a) : -(a)) /*!< Absolute value */
#endif

/* Macro -----------------------------------------------------------------------------------*/
#define LIMIT_16INT                 32767
#define MV_GET_SENSOR_ZERO_TIM      500   /*!< 获取传感器零点平均次数 */
#define GYRO_ACCEPTABLE_LEVEL       5.5f

/* Typedef ---------------------------------------------------------------------------------*/
accGyro_rawData_t read_raw;
accGyro_AHRSData_t imu_ahrsdata;

#if defined(QMI8658_USE_CALI)
qmi8658_cali g_cali;
#endif

extern MagnetAngle_t MagnetAngle_Angle;
/* Variables -------------------------------------------------------------------------------*/
bool start_calibation_flag = true;    //启动校准
uint8_t isCalibsteps = 0;             //校准步骤

extern quater_param_t Q_info;
extern euler_param_t eulerAngle;
extern accGyroData_t imu_rawData;
extern volatile uint64_t system_period;
/* Prototypes ------------------------------------------------------------------------------*/
void  Cali_imu_UpdateData(void);
void qmi8658_data_cali(unsigned char sensor, float data[3]);

/* Functions -------------------------------------------------------------------------------*/
/**
  * @brief
  * @param[in]
  * @param[out]
  * @return
  * @details
  */
void Cali_imu_Setzero(void)
{
  if (isCalibsteps == 0)  //Calibrtate Acc
  {
    Qmi8658_read_acc_xyz(read_raw.acc);
    //printf("{read_raw.acc:%f, %f, %f}\n", read_raw.acc[0], read_raw.acc[1],  read_raw.acc[2]);

    qmi8658_data_cali(1, read_raw.acc);
  }
  else if (isCalibsteps == 1)
  {
    Qmi8658_read_gyro_xyz(read_raw.gyr);
    //printf("{read_raw.gyr:%f, %f, %f}\n", read_raw.gyr[0], read_raw.gyr[1],  read_raw.gyr[2]);

    qmi8658_data_cali(2, read_raw.gyr);
  }
}

/**
  * @brief      重力加速度零偏校准
  * @param[in]
  * @param[out]
  * @return
  * @details
  */
#if defined(QMI8658_USE_CALI)
void qmi8658_data_cali(unsigned char sensor, float data[3])
{
  float data_diff[3];

  if (sensor == 1)  // accel
  {
    data_diff[0] = QFABS((data[0] - g_cali.acc_last[0]));
    data_diff[1] = QFABS((data[1] - g_cali.acc_last[1]));
    data_diff[2] = QFABS((data[2] - g_cali.acc_last[2]));
    g_cali.acc_last[0] = data[0];
    g_cali.acc_last[1] = data[1];
    g_cali.acc_last[2] = data[2];

    //qmi8658_log("acc diff : %f  ", (data_diff[0]+data_diff[1]+data_diff[2]));
    if ((data_diff[0] + data_diff[1] + data_diff[2]) < 0.5f)
    {
      if (g_cali.acc_cali_num == 0)
      {
        g_cali.acc_sum[0] = 0.0f;
        g_cali.acc_sum[1] = 0.0f;
        g_cali.acc_sum[2] = 0.0f;
      }
      if (g_cali.acc_cali_num < QMI8658_CALI_DATA_NUM)
      {
        g_cali.acc_cali_num++;
        g_cali.acc_sum[0] += data[0];
        g_cali.acc_sum[1] += data[1];
        g_cali.acc_sum[2] += data[2];
        if (g_cali.acc_cali_num == QMI8658_CALI_DATA_NUM)
        {
          if ((g_cali.acc_cali_flag == 0) && (data[2] < 11.8f) && (data[2] > 7.8f))
          {
            g_cali.acc_sum[0] = g_cali.acc_sum[0] / QMI8658_CALI_DATA_NUM;
            g_cali.acc_sum[1] = g_cali.acc_sum[1] / QMI8658_CALI_DATA_NUM;
            g_cali.acc_sum[2] = g_cali.acc_sum[2] / QMI8658_CALI_DATA_NUM;

            g_cali.acc_bias[0] = 0.0f - g_cali.acc_sum[0];
            g_cali.acc_bias[1] = 0.0f - g_cali.acc_sum[1];
            g_cali.acc_bias[2] = 9.807f - g_cali.acc_sum[2];

            printf("{AccDatReZero:%f,%f,%f} \n", g_cali.acc_bias[0], g_cali.acc_bias[1], g_cali.acc_bias[2]); //多次测量的均值

            g_cali.acc_cali_flag = 1;
            isCalibsteps = 1;
          }
          g_cali.imu_static_flag = 1;
          //qmi8658_log("qmi8658 acc static!!!\n");
        }
      }

      if (g_cali.imu_static_flag)
      {
        if (g_cali.acc_fix_flag == 0)
        {
          g_cali.acc_fix_flag = 1;
          g_cali.acc_fix[0] = data[0];
          g_cali.acc_fix[1] = data[1];
          g_cali.acc_fix[2] = data[2];
        }
      }
      else
      {
        g_cali.acc_fix_flag = 0;
        g_cali.gyr_fix_flag = 0;
      }
    }
    else
    {
      g_cali.acc_cali_num = 0;
      g_cali.acc_sum[0] = 0.0f;
      g_cali.acc_sum[1] = 0.0f;
      g_cali.acc_sum[2] = 0.0f;

      g_cali.imu_static_flag = 0;
      g_cali.acc_fix_flag = 0;
      g_cali.gyr_fix_flag = 0;
    }

    if (g_cali.acc_fix_flag)
    {
      if (g_cali.acc_fix_index != 0)
        g_cali.acc_fix_index = 0;
      else
        g_cali.acc_fix_index = 1;

      data[0] = g_cali.acc_fix[0] + g_cali.acc_fix_index * 0.01f;
      data[1] = g_cali.acc_fix[1] + g_cali.acc_fix_index * 0.01f;
      data[2] = g_cali.acc_fix[2] + g_cali.acc_fix_index * 0.01f;
    }
    if (g_cali.acc_cali_flag)
    {
      g_cali.acc[0] = data[0] + g_cali.acc_bias[0];
      g_cali.acc[1] = data[1] + g_cali.acc_bias[1];
      g_cali.acc[2] = data[2] + g_cali.acc_bias[2];
      data[0] = g_cali.acc[0];
      data[1] = g_cali.acc[1];
      data[2] = g_cali.acc[2];
    }
    else
    {
      g_cali.acc[0] = data[0];
      g_cali.acc[1] = data[1];
      g_cali.acc[2] = data[2];
    }
  }
  else if (sensor == 2)     // gyroscope
  {
    data_diff[0] = QFABS((data[0] - g_cali.gyr_last[0]));
    data_diff[1] = QFABS((data[1] - g_cali.gyr_last[1]));
    data_diff[2] = QFABS((data[2] - g_cali.gyr_last[2]));
    g_cali.gyr_last[0] = data[0];
    g_cali.gyr_last[1] = data[1];
    g_cali.gyr_last[2] = data[2];

    //qmi8658_log("gyr diff : %f  \n", (data_diff[0]+data_diff[1]+data_diff[2]));
    if (((data_diff[0] + data_diff[1] + data_diff[2]) < 1.0f)
        && ((data[0] > -1.0f) && (data[0] < 1.0f))
        && ((data[1] > -3.0f) && (data[1] < 3.0f))
        && ((data[2] > -1.0f) && (data[2] < 1.0f))
       )
    {
      if (g_cali.gyr_cali_num == 0)
      {
        g_cali.gyr_sum[0] = 0.0f;
        g_cali.gyr_sum[1] = 0.0f;
        g_cali.gyr_sum[2] = 0.0f;
      }
      if (g_cali.gyr_cali_num < QMI8658_CALI_DATA_NUM)
      {
        g_cali.gyr_cali_num++;
        g_cali.gyr_sum[0] += data[0];
        g_cali.gyr_sum[1] += data[1];
        g_cali.gyr_sum[2] += data[2];
        if (g_cali.gyr_cali_num == QMI8658_CALI_DATA_NUM)
        {
          if (g_cali.gyr_cali_flag == 0)
          {
            g_cali.gyr_sum[0] = g_cali.gyr_sum[0] / QMI8658_CALI_DATA_NUM;
            g_cali.gyr_sum[1] = g_cali.gyr_sum[1] / QMI8658_CALI_DATA_NUM;
            g_cali.gyr_sum[2] = g_cali.gyr_sum[2] / QMI8658_CALI_DATA_NUM;

            g_cali.gyr_bias[0] = 0.0f - g_cali.gyr_sum[0];
            g_cali.gyr_bias[1] = 0.0f - g_cali.gyr_sum[1];
            g_cali.gyr_bias[2] = 0.0f - g_cali.gyr_sum[2];

            printf("{GyroDatReZero:%f,%f,%f}\n", g_cali.gyr_bias[0], g_cali.gyr_bias[1], g_cali.gyr_bias[2]);  //多次测量的均值

            g_cali.gyr_cali_flag = 1;
            isCalibsteps = 2;
            start_calibation_flag = false;  //陀螺仪校准结束
          }
          g_cali.imu_static_flag = 1;
          //qmi8658_log("qmi8658 gyro static!!!\n");
        }
      }

      if (g_cali.imu_static_flag)
      {
        if (g_cali.gyr_fix_flag == 0)
        {
          g_cali.gyr_fix_flag = 1;
          g_cali.gyr_fix[0] = data[0];
          g_cali.gyr_fix[1] = data[1];
          g_cali.gyr_fix[2] = data[2];
        }
      }
      else
      {
        g_cali.gyr_fix_flag = 0;
        g_cali.acc_fix_flag = 0;
      }
    }
    else
    {
      g_cali.gyr_cali_num = 0;
      g_cali.gyr_sum[0] = 0.0f;
      g_cali.gyr_sum[1] = 0.0f;
      g_cali.gyr_sum[2] = 0.0f;

      g_cali.imu_static_flag = 0;
      g_cali.gyr_fix_flag = 0;
      g_cali.acc_fix_flag = 0;
    }

    if (g_cali.gyr_fix_flag)
    {
      if (g_cali.gyr_fix_index != 0)
        g_cali.gyr_fix_index = 0;
      else
        g_cali.gyr_fix_index = 1;

      data[0] = g_cali.gyr_fix[0] + g_cali.gyr_fix_index * 0.00005f;
      data[1] = g_cali.gyr_fix[1] + g_cali.gyr_fix_index * 0.00005f;
      data[2] = g_cali.gyr_fix[2] + g_cali.gyr_fix_index * 0.00005f;
    }

    if (g_cali.gyr_cali_flag)
    {
      g_cali.gyr[0] = data[0] + g_cali.gyr_bias[0];
      g_cali.gyr[1] = data[1] + g_cali.gyr_bias[1];
      g_cali.gyr[2] = data[2] + g_cali.gyr_bias[2];
      data[0] = g_cali.gyr[0];
      data[1] = g_cali.gyr[1];
      data[2] = g_cali.gyr[2];
    }
    else
    {
      g_cali.gyr[0] = data[0];
      g_cali.gyr[1] = data[1];
      g_cali.gyr[2] = data[2];
    }
  }
}
#endif

/**
 * @brief   :经过校准后的数据
 * @param   :
 * @retva   :
 */
void  Cali_imu_UpdateAhrsData(void)
{
  Cali_imu_UpdateData();
	QMC5883L_RawDatatoMagangle();
	
  algo_mahony_update(imu_ahrsdata.gyr[0],imu_ahrsdata.gyr[1],imu_ahrsdata.gyr[2],imu_ahrsdata.acc[0],imu_ahrsdata.acc[1],imu_ahrsdata.acc[2],imu_ahrsdata.mag[0],imu_ahrsdata.mag[1],imu_ahrsdata.mag[2]);
	
	guitdk_algo_visualizer(1,log_get_time(),imu_ahrsdata.acc[0]/ONE_G,imu_ahrsdata.acc[1]/ONE_G,imu_ahrsdata.acc[2]/ONE_G,
													g_cali.acc_bias[0],g_cali.acc_bias[1],g_cali.acc_bias[2],3);
	guitdk_algo_visualizer(2,log_get_time(),imu_ahrsdata.gyr[0],imu_ahrsdata.gyr[1],imu_ahrsdata.gyr[2],
													g_cali.gyr_bias[0],g_cali.gyr_bias[1],g_cali.gyr_bias[2],3);
	guitdk_algo_visualizer(3,log_get_time(),imu_ahrsdata.mag[0],imu_ahrsdata.mag[1],imu_ahrsdata.mag[2],
													g_cali.mag_bias[0],g_cali.mag_bias[1],g_cali.mag_bias[2],3);
	guitdk_algo_visualizer(4,log_get_time(),Q_info.q0,Q_info.q1,Q_info.q2,Q_info.q3,eulerAngle.yaw,0,0);	
	guitdk_algo_visualizer(5,log_get_time(),eulerAngle.yaw, eulerAngle.pitch, eulerAngle.roll, eulerAngle.yaw,0,0,0);
	guitdk_algo_visualizer(6,log_get_time(),Q_info.q0,Q_info.q1,Q_info.q2,Q_info.q3,0,0,0);	
	guitdk_algo_visualizer(7,NULL,eulerAngle.yaw, eulerAngle.pitch, eulerAngle.roll, 0,0,0,0);		
	guitdk_algo_visualizer(8,NULL,0,0,0,0,0,0,0);			
}

/**
  * @brief      陀螺仪 加速度计校准数据更新
  * @param[in]
  * @param[out]
  * @return
  * @details
  */
void  Cali_imu_UpdateData(void)
{
  float GyroDatReZero[3], AccDatReZero[3];
  float read_temp_dat[3] = {0, 0, 0};
  volatile float data[3] = {0, 0, 0};

  GyroDatReZero[0] = g_cali.gyr_bias[0];
  GyroDatReZero[1] = g_cali.gyr_bias[1];
  GyroDatReZero[2] = g_cali.gyr_bias[2];

  read_temp_dat[0] = imu_rawData.gyr[0];
  read_temp_dat[1] = imu_rawData.gyr[1];
  read_temp_dat[2] = imu_rawData.gyr[2];

  read_temp_dat[0] += GyroDatReZero[0];
  read_temp_dat[1] += GyroDatReZero[1];
  read_temp_dat[2] += GyroDatReZero[2];

  imu_ahrsdata.gyr[0] = read_temp_dat[0];
  imu_ahrsdata.gyr[1] = read_temp_dat[1];
  imu_ahrsdata.gyr[2] = read_temp_dat[2];

  //printf("{imu_ahrsdata.gyr:%f,%f,%f}\n", imu_ahrsdata.gyr[0], imu_ahrsdata.gyr[1], imu_ahrsdata.gyr[2]);   //经过校准后的陀螺仪数据

  AccDatReZero[0] = g_cali.acc_bias[0];
  AccDatReZero[1] = g_cali.acc_bias[1];
  AccDatReZero[2] = g_cali.acc_bias[2];

  read_temp_dat[0] = imu_rawData.acc[0];
  read_temp_dat[1] = imu_rawData.acc[1];
  read_temp_dat[2] = imu_rawData.acc[2];

  //if (AccDatReZero[0] < 0)
  {
    read_temp_dat[0] += AccDatReZero[0];
  }
  //else read_temp_dat[0] -= AccDatReZero[0];

  //if (AccDatReZero[1] < 0)
  {
    read_temp_dat[1] += AccDatReZero[1];
  }
  //else read_temp_dat[1] -= AccDatReZero[1];

  //if (AccDatReZero[2] < 0)
  {
    read_temp_dat[2] += AccDatReZero[2];
  }
  //else read_temp_dat[2] -= AccDatReZero[2];

  imu_ahrsdata.acc[0] = read_temp_dat[0];
  imu_ahrsdata.acc[1] = read_temp_dat[1];
  imu_ahrsdata.acc[2] = read_temp_dat[2];

  //printf("{imu_ahrsdata.acc:%f,%f,%f}\n", imu_ahrsdata.acc[0], imu_ahrsdata.acc[1], imu_ahrsdata.acc[2]);  //经过校准后的加速度计数据
}


