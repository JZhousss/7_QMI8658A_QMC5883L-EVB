/**
  *  _____  _____  _      __ 
  * |_   _||_   _|| \    /  |
  *   | |    | |  |  \ _/   |
  *   | |    | |  |         |
  *   | |   _| |_ | |\   /| |
  *   \_/   \___/ \_| \_/ |_/
  ******************************************************************************
  * @file    main.c
  * @author  by Tim
  * @brief   Main program body
  * @version 
  ******************************************************************************
  * @attention
  *
	* 1.使用Standard Peripheral Library V3.5.0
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
#include <stdio.h>
#include <math.h>
#include <string.h>

#include "spi.h"
#include "sys.h"
#include "usart.h"
#include "queue.h"
#include "data_queue.h"
#include "iap.h"
#include "delay.h"

#include "QMI8658.h"
#include "QMI8658_spi.h"

/* Define ----------------------------------------------------------------------------------*/
/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
/* Variables -------------------------------------------------------------------------------*/
uint8_t fail_cnt = 0;
uint8_t sucess_cnt = 0;

/* Prototypes ------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/
void SPI_Init_Qmi8658(void);

/**
 * @brief 	qst_evb_imu_tim
 * @param 	
 * @return 
 * @details 读原始数据
 * @date    2023.05.07
 */
void qst_evb_imu_tim(void)
{
	unsigned char int_status = Qmi8658_readStatusInt();
	if (int_status == 0x01)
	{
		delay_ms(6);
	}
	if (int_status == 0x01||int_status == 0x03)
	{
		sucess_cnt++;
		Qmi8658_read_xyz(algo_imu.acc, algo_imu.gyr, NULL);
	}
	else
	{
		fail_cnt++;
		return;
	}
}

/**
 * @brief 	qst_evb_imu_tim
 * @param 	
 * @return 
 * @details 读原始数据
 * @date    2023.05.07
 */
int main(void)
{
	delay_init();
	SPI_Init_Qmi8658();
	Qmi8658_init();
	
	while (1)
	{
		qst_evb_imu_tim();
		delay_ms(10);	
	}
}

