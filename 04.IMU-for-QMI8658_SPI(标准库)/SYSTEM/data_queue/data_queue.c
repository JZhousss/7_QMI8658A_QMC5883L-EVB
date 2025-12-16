#include "data_queue.h"
//#include "delay.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

ringBuffer_t    QUDATA_buffer; //定义一个结构体
dataring_t    QUDATA_data; //定义一个数据结构体





W5500_Buffer_t    W5500_QUDATA_buffer; //定义一个结构体
Wdataring_t    WQUDATA_data; //定义一个结构体








/*  没有采用链表环形队列 
    初始化环形队列

*/
void RingBuf_init(void)
{

  QUDATA_buffer.headPosition=0;//头指向0
  QUDATA_buffer.tailPositon=0;//尾指向0
	
	QUDATA_data.data = 0;//读取字节流缓存器用单个字节
  QUDATA_data.c=0;//字节流调取字节计数
  QUDATA_data.a_bits=0;//记字节长度
  QUDATA_data.i=0;//打印用
  QUDATA_data.st_timer=0;//计时开关
	QUDATA_data.stmshijian=0;//计时变量	
	
}


/**
* @brief 写一个字节到环形缓冲区
* @param data：待写入的数据
* @return none
*/

void RingBuf_Write(unsigned char data)
{
  QUDATA_buffer.ringBuf[QUDATA_buffer.tailPositon]=data;     //从尾部追加
  if(++QUDATA_buffer.tailPositon>=BUFFER_MAX)         //尾节点偏移
    QUDATA_buffer.tailPositon=0;                      //大于数组最大长度 归零 形成环形队列
  if(QUDATA_buffer.tailPositon == QUDATA_buffer.headPosition)//如果尾部节点追到头部节点，则修改头节点偏移位置丢弃早期数据
    if(++QUDATA_buffer.headPosition>=BUFFER_MAX)
      QUDATA_buffer.headPosition=0;
}
  

/**
* @brief 读取环形缓冲区的一个字节的数据
* @param *pData:指针，用于保存读取到的数据
* @return 1表示缓冲区是空的，0表示读取数据成功
*/
u8 RingBuf_Read(unsigned char* pData)
{
  if(QUDATA_buffer.headPosition == QUDATA_buffer.tailPositon)    //如果头尾接触表示缓冲区为空
    {
            return 1;   //返回1，环形缓冲区是空的
    }
  else
  {
    *pData=QUDATA_buffer.ringBuf[QUDATA_buffer.headPosition];    //如果缓冲区非空则取头节点值并偏移头节点
    if(++QUDATA_buffer.headPosition>=BUFFER_MAX)
      QUDATA_buffer.headPosition=0;
    return 0;     //返回0，表示读取数据成功
  }
}
 
/*
   @返回缓存区大小
*/
u16 RingBuf_Number(void)
{

	return strlen((char*)QUDATA_buffer.ringBuf);

}


//-----------------------------------------------------------------------------------------------------------------
/*  没有采用链表环形队列 
    初始化环形队列

*/
void W_RingBuf_init(void)
{

  W5500_QUDATA_buffer.W_headPosition=0;//头指向0
  W5500_QUDATA_buffer.W_tailPositon=0;//尾指向0
	
	WQUDATA_data.Wdata = 0;//读取字节流缓存器用单个字节
  WQUDATA_data.Wc=0;//字节流调取字节计数
  WQUDATA_data.Wa_bits=0;//记字节长度
  WQUDATA_data.Wi=0;//打印用
  WQUDATA_data.Wst_timer=0;//计时开关
	WQUDATA_data.Wstmshijian=0;//计时变量	
	
}
 
/**
* @brief 写一个字节到环形缓冲区
* @param data：待写入的数据
* @return none
*/

void W_RingBuf_Write(unsigned char data)
{
  W5500_QUDATA_buffer.W_ringBuf[W5500_QUDATA_buffer.W_tailPositon]=data;     //从尾部追加
	
  if(++W5500_QUDATA_buffer.W_tailPositon>=W_BUFFER_MAX)         //尾节点偏移
    W5500_QUDATA_buffer.W_tailPositon=0;                      //大于数组最大长度 归零 形成环形队列
  if(W5500_QUDATA_buffer.W_tailPositon == W5500_QUDATA_buffer.W_headPosition)//如果尾部节点追到头部节点，则修改头节点偏移位置丢弃早期数据
    if(++W5500_QUDATA_buffer.W_headPosition>=W_BUFFER_MAX)
      W5500_QUDATA_buffer.W_headPosition=0;
}
  

/**
* @brief 读取环形缓冲区的一个字节的数据
* @param *pData:指针，用于保存读取到的数据
* @return 1表示缓冲区是空的，0表示读取数据成功
*/
u8 W_RingBuf_Read(unsigned char* pData)
{
  if(W5500_QUDATA_buffer.W_headPosition == W5500_QUDATA_buffer.W_tailPositon)    //如果头尾接触表示缓冲区为空
    {
            return 1;   //返回1，环形缓冲区是空的
    }
  else
  {
    *pData=W5500_QUDATA_buffer.W_ringBuf[W5500_QUDATA_buffer.W_headPosition];    //如果缓冲区非空则取头节点值并偏移头节点
    if(++W5500_QUDATA_buffer.W_headPosition>=W_BUFFER_MAX)
      W5500_QUDATA_buffer.W_headPosition=0;
    return 0;     //返回0，表示读取数据成功
  }
}
 
/*
   @返回缓存区大小
*/
u16 W_RingBuf_Number(void)
{

	return strlen((char*)W5500_QUDATA_buffer.W_ringBuf);

}















