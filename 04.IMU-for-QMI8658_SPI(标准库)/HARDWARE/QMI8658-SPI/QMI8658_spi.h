#ifndef __SPI_H
#define __SPI_H

#include "stm32f10x.h"
#include <stdio.h>

#define Dummy_Byte                0xFF
/*命令定义-结尾*******************************/


/*SPI接口定义-开头****************************/
#define QMI8658_SPI                           SPI1
#define QMI8658_SPI_CLK                       RCC_APB2Periph_SPI1
#define QMI8658_SPI_CLK_INIT                  RCC_APB2PeriphClockCmd

#define QMI8658_SPI_SCK_PIN                   GPIO_Pin_5                  
#define QMI8658_SPI_SCK_GPIO_PORT             GPIOA                       
#define QMI8658_SPI_SCK_GPIO_CLK              RCC_AHB1Periph_GPIOA
#define QMI8658_SPI_SCK_PINSOURCE             GPIO_PinSource5
#define QMI8658_SPI_SCK_AF                    GPIO_AF_SPI1

#define QMI8658_SPI_MISO_PIN                  GPIO_Pin_6                
#define QMI8658_SPI_MISO_GPIO_PORT            GPIOA                   
#define QMI8658_SPI_MISO_GPIO_CLK             RCC_AHB1Periph_GPIOA
#define QMI8658_SPI_MISO_PINSOURCE            GPIO_PinSource6
#define QMI8658_SPI_MISO_AF                   GPIO_AF_SPI1

#define QMI8658_SPI_MOSI_PIN                  GPIO_Pin_7                
#define QMI8658_SPI_MOSI_GPIO_PORT            GPIOA                      
#define QMI8658_SPI_MOSI_GPIO_CLK             RCC_AHB1Periph_GPIOA
#define QMI8658_SPI_MOSI_PINSOURCE            GPIO_PinSource7
#define QMI8658_SPI_MOSI_AF                   GPIO_AF_SPI1

#define QMI8658_CS_PIN                        GPIO_Pin_4              
#define QMI8658_CS_GPIO_PORT                  GPIOA                     
#define QMI8658_CS_GPIO_CLK                   RCC_AHB1Periph_GPIOA

/*SPI接口定义-结尾****************************/

/*等待超时时间*/
#define SPIT_FLAG_TIMEOUT         ((uint32_t)0x1000)
#define SPIT_LONG_TIMEOUT         ((uint32_t)(10 * SPIT_FLAG_TIMEOUT))

/*信息输出*/
#define Qmi8658_DEBUG_ON         1

#define Qmi8658_INFO(fmt,arg...)         printf("<<-Qmi8658-INFO->> "fmt"\n",##arg)
#define Qmi8658_ERROR(fmt,arg...)        printf("<<-Qmi8658-ERROR->> "fmt"\n",##arg)
#define Qmi8658_DEBUG(fmt,arg...)       do{\
                                          if(Qmi8658_DEBUG_ON)\
                                          printf("<<-Qmi8658-DEBUG->> [%d]"fmt"\n",__LINE__, ##arg);\
                                          }while(0)



void SPI_Init_Qmi8658(void);
u16 qst_imu_spi_write(u8 reg, u8 value);
																					
u16 qst_8658_spi_read(unsigned char reg, unsigned char* buf, unsigned short len); 
																					
u16 qst_imu_spi_write_bytes(unsigned char reg, unsigned char* pbuf, unsigned short len);   
																					
u8 SPI_Qmi8658_ReadByte(void);
u8 SPI_Qmi8658_SendByte(u8 byte);
u16 SPI_Qmi8658_SendHalfWord(u16 HalfWord);
void SPI_Qmi8658_WaitForWriteEnd(void);

#endif /* __SPI_H */

