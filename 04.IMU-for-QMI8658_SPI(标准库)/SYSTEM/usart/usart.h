#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "sys.h" 

/*****************************************串口1初始化*******************************************/
#define USART1_REC_LEN  			512  	//定义最大接收字节数 200
#define EN_USART1_RX 			1		//使能（1）/禁止（0）串口1接收			
extern  char  USART1_RX_BUF[USART1_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 USART1_RX_STA;         		//接收状态标记	
void uart1_init(u32 bound);//串口1波特率
//void USART1_Send_Byte(u8 byte);//发送1个字节
//void USART1_Send_Byte_len(u8 *str , u16 ci);//发送字符串

void USART1_Send_Byte(unsigned char byte);
void USART1_Send_Str(char *str);

/*****************************************串口2初始化*******************************************/
#define USART2_REC_LEN  			512  	//定义最大接收字节数 200
#define EN_USART2_RX 			1		//使能（1）/禁止（0）串口2接收	
extern char  USART2_RX_BUF[USART2_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 USART2_RX_STA;         		//接收状态标记	
void uart2_init(u32 bound);//串口2波特率
void USART2_Send_Byte(u8 Byte);//串口2发送1个字节
u8 USART2_Send_Str(u8 *str , u16 ci);
/*****************************************串口3初始化*******************************************/
#define USART3_REC_LEN  			512//定义最大接收字节数 512
#define EN_USART3_RX 			1		//使能（1）/禁止（0）串口3接收
//#define RS485_RE         PCout(12)// RS485控制引脚  	
extern char USART3_RX_BUF[USART3_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 USART3_RX_STA;         		//接收状态标记	
void uart3_init(u32 bound);//串口3波特率
void USART3_Send_Byte(unsigned char byte);//串口3发送1个字节
//void USART3_Send_Str(u8 *str , u16 ci);
//void USART3_Send_Str(char *str , u16 ci);
void USART3_Send_Str(char *str);
//void Printf(USART_TypeDef* USARTx, char* fmt, ...);
void USART3_Send_N16(u32 n);

///*****************************************串口4初始化*******************************************/
//#define UART4_REC_LEN  			260  	//定义最大接收字节数 200
//#define EN_UART4_RX 			1		//使能（1）/禁止（0）串口4接收
//extern char  UART4_RX_BUF[UART4_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
//extern u16 UART4_RX_STA;         		//接收状态标记	
//void uart4_init(u32 bound);
//void USART4_Send_Byte(unsigned char byte);
//void UART4_Send_Str(char *str);

///*****************************************串口5初始化*******************************************/
//#define UART5_REC_LEN  			260  	//定义最大接收字节数 200
//#define EN_UART5_RX 			1		//使能（1）/禁止（0）串口5接收
//extern char  UART5_RX_BUF[UART5_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
//extern u16 UART5_RX_STA;         		//接收状态标记	
//void uart5_init(u32 bound);
//void USART5_Send_Byte(unsigned char byte);
//void UART5_Send_Str(char *str);







#endif

