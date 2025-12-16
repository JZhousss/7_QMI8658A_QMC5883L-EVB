#ifndef __DATA_QUEUE_H
#define __DATA_QUEUE_H
#include "sys.h"
 
//-----------------------------------------------------------第一个缓存区-----------------
#define BUFFER_MAX  1024               //缓冲区大小

typedef struct 
{
  unsigned char headPosition;        //缓冲区头部位置
  unsigned char tailPositon;         //缓冲区尾部位置
  unsigned char ringBuf[BUFFER_MAX]; //缓冲区数组
}ringBuffer_t;
extern   ringBuffer_t    QUDATA_buffer; //定义一个结构体


typedef struct 
{
	 u8   data;//读取字节流缓存器用单个字节
   int	c;//字节流调取字节计数
   char strs[512];//保存正确参数的缓存
   u32 	a_bits;//记字节长度
	 u32  i;//打印用
   u8	  st_timer;//计时开关
	 u8 stmshijian;//计时变量	
}dataring_t;
extern   dataring_t    QUDATA_data; //定义一个结构体



//-----------------------------------------------------------第 二个缓存区-----------------
#define W_BUFFER_MAX  1024               //缓冲区大小

typedef struct 
{
  unsigned char W_headPosition;        //缓冲区头部位置
  unsigned char W_tailPositon;         //缓冲区尾部位置
  unsigned char W_ringBuf[W_BUFFER_MAX]; //缓冲区数组
}W5500_Buffer_t;
extern   W5500_Buffer_t    W5500_QUDATA_buffer; //定义一个结构体


typedef struct 
{
	 u8   Wdata;//读取字节流缓存器用单个字节
   int	Wc;//字节流调取字节计数
   char Wstrs[512];//保存正确参数的缓存
   u32 	Wa_bits;//记字节长度
	 u32  Wi;//打印用
   u8	  Wst_timer;//计时开关
	 u8   Wstmshijian;//计时变量	
}Wdataring_t;
extern   Wdataring_t    WQUDATA_data; //定义一个结构体










//-----------------------------------------------------------第一个缓存区-----------------

void RingBuf_Write(unsigned char data);

u8 RingBuf_Read(unsigned char* pData);

void RingBuf_init(void);//初始化环形队列

u16 RingBuf_Number(void);//获取缓冲数据长度


//-----------------------------------------------------------第 二个缓存区-----------------
void W_RingBuf_Write(unsigned char data);

u8 W_RingBuf_Read(unsigned char* pData);

void W_RingBuf_init(void);//初始化环形队列

u16 W_RingBuf_Number(void);//获取缓冲数据长度

	 				    
#endif
