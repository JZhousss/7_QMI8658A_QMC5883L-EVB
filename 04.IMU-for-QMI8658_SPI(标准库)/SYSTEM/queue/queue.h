#ifndef __QUEUE_H
#define __QUEUE_H
#include "sys.h"



#define  Queue_depth  2  //队列深度
#define  Queue_len    512  //队列数据长度


//结构体声明  
typedef struct
	{ 
	               u8 queue_top; //头      队列头
	               u8 queue_bottom; //尾   队列尾
	               u8 queue_Data[Queue_depth][Queue_len];//详细解释为u8字节长度为50字节的15个矩阵深度
  }data_queue_t;//结构体名称


	
typedef enum _QUEUE_NAME{

//    LED_QUEUE, /* 队列名称 ...*/
//	
//    KEY_QUEUE,	
//	  GPS_QUEUE,
//	
//	  LY_QUEUE,
//	
	  AIR724_QUEUE,
	
	  UART485_QUEUE,	
	
	  HLW8032_QUEUE,	
	
	  W5500_QUEUE,
    //...这里添加队列

    QUEUE_MAX /* 队列名称 在这里表示最大队列数量(枚举) */                                     
}QUEUE_NAME;
	
	
void queue_Data_Clear(u8 num);//清消息队列	 	
	
u8 Get_queue_Length(u8 num);//获取队列长度

//u8 add_queue_data(u8 num,u8 *buf,u16 length);//装载队列数据

//u8 acc_queue_data(u8  num,u8 *buf);//从队列获取消息

u8 add_queue_data(u8 num,char *buf,u16 length);

u8 acc_queue_data(u8  num,char *buf); 				    
#endif

