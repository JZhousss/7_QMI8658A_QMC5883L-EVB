/**
  *
  ******************************************************************************
  * @file    driver_i2c.h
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
  * DISCLAIMED. IN NO EVENT SHALL  「Thunder Studio」.  BE LIABLE FOR ANY
  * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
  * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
  * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
  * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
  * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  */
	
#ifndef __DRIVER_I2C_H
#define __DRIVER_I2C_H

#include "stm32f1xx_hal.h"

/************************* I2C 硬件相关定义 *************************/
#define I2C_1                    I2C1
#define I2C1_CLK_EN()           __HAL_RCC_I2C1_CLK_ENABLE()

#define I2C1_ClockSpeed         (400000)
#define I2C1_FORCE_RESET()      __HAL_RCC_I2C1_FORCE_RESET()
#define I2C1_RELEASE_RESET()    __HAL_RCC_I2C1_RELEASE_RESET()

#define SCL1_PIN                 GPIO_PIN_6
#define SCL1_PORT                GPIOB
#define SCL1_PIN_CLK_EN()        __HAL_RCC_GPIOB_CLK_ENABLE()
    
#define SDA1_PIN                 GPIO_PIN_7
#define SDA1_PORT                GPIOB
#define SDA1_PIN_CLK_EN()        __HAL_RCC_GPIOB_CLK_ENABLE()

#define I2C_2                   I2C2
#define I2C2_CLK_EN()           __HAL_RCC_I2C2_CLK_ENABLE()

#define I2C2_ClockSpeed         (100000)
#define I2C2_FORCE_RESET()      __HAL_RCC_I2C2_FORCE_RESET()
#define I2C2_RELEASE_RESET()    __HAL_RCC_I2C2_RELEASE_RESET()

#define SCL2_PIN                 GPIO_PIN_10
#define SCL2_PORT                GPIOB
#define SCL2_PIN_CLK_EN()        __HAL_RCC_GPIOB_CLK_ENABLE()
    
#define SDA2_PIN                 GPIO_PIN_11
#define SDA2_PORT                GPIOB
#define SDA2_PIN_CLK_EN()        __HAL_RCC_GPIOB_CLK_ENABLE()
/************************* I2C 硬件相关定义结束 *************************/

#define I2Cx_TIMEOUT_MAX                300


int i2c1_read_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len);
int i2c1_write_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len);
int i2c2_read_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len);
int i2c2_write_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len);	

extern I2C_HandleTypeDef  hi2c2; 
extern void MX_I2C1_Init(void);
extern void MX_I2C2_Init(void);
#endif  

