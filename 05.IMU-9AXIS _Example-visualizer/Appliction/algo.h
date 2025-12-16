#ifndef ALGO_H
#define ALGO_H

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdbool.h>
#include <math.h>

/* Includes --------------------------------------------------------------------------------*/
#define USER_MAHONY_FILTER  				0     /*!< 1:User mutual filter */
#define	USER_MAHONY_FILTER_II				0
#define	USER_MAHONY_FILTER_III			1

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
typedef struct
{
  double q0, q1, q2, q3;
} quater_param_t;

typedef struct
{
  double pitch, roll, yaw;
} euler_param_t;

/* Variables -------------------------------------------------------------------------------*/
/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/
extern void algo_mahony_update(float gx, float gy, float gz, float ax, float ay, float az,float mx, float my, float mz);
extern void MahonyAHRSupdateIMU(float gx, float gy, float gz, float ax, float ay, float az);

extern void IMU_Comput(float gx, float gy, float gz, float ax, float ay, float az);
#endif