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
#ifndef _CALIBRATION_H
#define _CALIBRATION_H

/* Includes --------------------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

/* Define ----------------------------------------------------------------------------------*/
#define AcceMax_1G      4096
#define GRAVITY_MSS     9.80665f
#define ACCEL_TO_1G     GRAVITY_MSS/AcceMax_1G
#define One_G_TO_Accel  AcceMax_1G/GRAVITY_MSS

#define MV_ACC_RP       4096      /*!< 16bit for ±8g */
#define MV_GYRO_ANG_RP  16.0f     /*!< 16bit for ±34.9angle/s 32768/34.9 = 938.90f*/

#define QMI8658_CALI_DATA_NUM   200

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/** @defgroup 驱动层原始数据
  * @{
  */
typedef struct
{
  float acc[3];
  float gyr[3];
	float mag[3];
} accGyro_rawData_t, accGyro_AHRSData_t;
/**
  * @}
  */

typedef struct  accGyroData
{
  float x;
  float y;
  float z;
} __accGyroData;

typedef struct qmi8658_cali
{
  float     acc_last[3];
  float     acc[3];
  float     acc_fix[3];
  float     acc_bias[3];
  float     acc_sum[3];

  float     gyr_last[3];
  float     gyr[3];
  float     gyr_fix[3];
  float     gyr_bias[3];
  float     gyr_sum[3];

	float 		mag_bias[3];
	
  unsigned char imu_static_flag;
  unsigned char acc_fix_flag;
  unsigned char gyr_fix_flag;
  char      acc_fix_index;
  unsigned char gyr_fix_index;

  unsigned char acc_cali_flag;
  unsigned char gyr_cali_flag;
  unsigned short  acc_cali_num;
  unsigned short  gyr_cali_num;

//    unsigned char acc_avg_num;
//    unsigned char gyr_avg_num;
} qmi8658_cali;

typedef struct
{
  float x;
  float y;
  float z;
} Acce_Unit;

enum
{
  FALSE = 0,
  TRUE = !FALSE
};

/* Variables -------------------------------------------------------------------------------*/
extern volatile float Gyro_Length, Gyro_LengthFil;
extern volatile float gyro_x, gyro_y, gyro_z, acc_x, acc_y, acc_z;
extern _Bool HaveCal_flag;
/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/
void Cali_imu_Setzero(void);
void Cali_imu_UpdateAhrsData(void);

uint8_t Accel_Calibartion(void);

#endif

