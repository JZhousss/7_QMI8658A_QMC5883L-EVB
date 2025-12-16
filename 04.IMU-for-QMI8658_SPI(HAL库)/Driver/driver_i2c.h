/**
  *
  ******************************************************************************
  * @file    driver_i2c.h
  * @author  Tim
  * @brief   
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 FOXTAR. 
	* All rights reserved.</center></h2>

  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
  * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
  * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL  FOXTAR BE LIABLE FOR ANY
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
#define I2Cx                    I2C1
#define I2Cx_CLK_EN()           __HAL_RCC_I2C1_CLK_ENABLE()

#define I2Cx_ClockSpeed         (400000)
#define I2Cx_FORCE_RESET()      __HAL_RCC_I2C1_FORCE_RESET()
#define I2Cx_RELEASE_RESET()    __HAL_RCC_I2C1_RELEASE_RESET()

#define SCL_PIN                 GPIO_PIN_6
#define SCL_PORT                GPIOB
#define SCL_PIN_CLK_EN()        __HAL_RCC_GPIOB_CLK_ENABLE()
    
#define SDA_PIN                 GPIO_PIN_7
#define SDA_PORT                GPIOB
#define SDA_PIN_CLK_EN()        __HAL_RCC_GPIOB_CLK_ENABLE()
/************************* I2C 硬件相关定义结束 *************************/

#define I2Cx_TIMEOUT_MAX                300
 

int i2c1_read_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len);
int i2c1_write_reg(void *i2cHandle, unsigned char slaveaddr, unsigned char reg, unsigned char *data, unsigned int len);

extern void MX_I2C1_Init(void);
#endif  
