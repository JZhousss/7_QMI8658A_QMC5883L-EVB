#include "queue.h"
//#include "delay.h"

data_queue_t   QUEUE[QUEUE_MAX];//声明队列数组
 
/*************************************************************
*函数名称:void queue_Data_Clear(u8 num) 
*任务功能:清消息队列
*输入参数:num  队列名称(名称在queue.h的枚举变量中)
*输出参数:无
*执行时间:
*创建时间: 2021.4.8
*注意 #define  Queue_depth  16  //队列深度    所有队列相同
      #define  Queue_len    255  //队列长度   所有队列相同
*************************************************************/
void queue_Data_Clear(u8 num)  
{ 
//	volatile 	u8 ucLen = 0; //声明保存长度的变量
//	ucLen = QUEUE[num].queue_bottom;
	//以上2句是为了不报警告
	 QUEUE[num].queue_top = 0;
	 QUEUE[num].queue_bottom = 0;//队列的头尾清零即队列清零
}
/*************************************************************
*函数名称:u8 Get_queue_Length(u8 num)
*任务功能:获取队列长度
*输入参数::num  队列名称(名称在queue.h的枚举变量中)
*输出参数:获取的数值就是当前队列中的消息数量
*执行时间:
*创建时间: 2021.4.8
*注意 #define  Queue_depth  16  //队列深度    所有队列相同
      #define  Queue_len    255  //队列长度   所有队列相同
*************************************************************/
u8 Get_queue_Length(u8 num)
{
	volatile u16 ucLen = 0; //声明保存长度的变量
	
	    //判断队列的头是不是大于等于消息类型的最大深度 或 消息的尾大于等于消息类型的最大深度
	if((QUEUE[num].queue_top >= Queue_depth)||(QUEUE[num].queue_bottom >= Queue_len)) //
	   { 
			queue_Data_Clear(num);//清除队列消息 
		 }
		 //判断队列的尾大于等于队列的头
  if(QUEUE[num].queue_bottom >= QUEUE[num].queue_top)
  	{
     ucLen = QUEUE[num].queue_bottom  - QUEUE[num].queue_top; //尾指针 - 头指针  =  队列长度
		}
  else //尾指针 小于  头指针
	 {
		 ucLen =  QUEUE[num].queue_bottom  +  Queue_depth  -  QUEUE[num].queue_top;  //尾指针 + 头指针  =  队列长度
	 }
  return ucLen; //返回队列长度,即深度

}
/*************************************************************
*函数名称:u8 add_queue_data(u8 num,u8 *buf,u8 length)
*任务功能:装载队列数据
*输入参数::num  队列名称(名称在queue.h的枚举变量中)   
                buf  装入的缓存名称    
               length装入的数据长度
*输出参数:成功返回1   失败返回0
*执行时间:
*创建时间: 2021.4.8
*注意 #define  Queue_depth  16  //队列深度    所有队列相同
      #define  Queue_len    255  //队列长度   所有队列相同
*************************************************************/
u8 add_queue_data(u8 num,char *buf,u16 length)
{
	//volatile
	u16 ucLen = 0; 
  ucLen = Get_queue_Length(num);//获取队列长度 
	if(ucLen >= Queue_depth-1) //满 
		{ 
		  return 0; //操作退出
		} 
	if(length>(Queue_len-2)) //如果要写入的队列长度  大于  最大长度 1024 -2  个字节的长度标识符 
	  {
		  length=(Queue_len-2); //只能存放预定长度的字节(此处容错不怎么好,后期改进,使用时注意写入字节的长度)
	  }
 
		 //头2个字节为整串的长度
		 QUEUE[num].queue_Data[QUEUE[num].queue_bottom][0]= (length>>8)&0xFF;//长度从队尾插入 //下标[0];表示数据长度
		 QUEUE[num].queue_Data[QUEUE[num].queue_bottom][1]= length&0xFF;//长度从队尾插入 //下标[0];表示数据长度		
		
		
		
	  for(ucLen=0;ucLen<length;ucLen++)//循环将数据写入
     {	
	        QUEUE[num].queue_Data[ QUEUE[num].queue_bottom][2+ucLen] = buf[ucLen];			 
     }
		  QUEUE[num].queue_bottom++; //结构体队列.低++
   
		if( QUEUE[num].queue_bottom >= Queue_depth) 
		{
			  QUEUE[num].queue_bottom = 0;
		}

return 1;

}
/*************************************************************
*函数名称:u8 acc_queue_data(u8  num,u8 *buf) 
*任务功能:从队列获取消息
*输入参数::num  队列名称(名称在queue.h的枚举变量中)     buf  卸载的缓存名称    队列数据中的第一个字节为  长度  
*输出参数:成功返回1   失败返回0
*执行时间:
*创建时间: 2021.4.8
*注意 #define  Queue_depth  16  //队列深度    所有队列相同
      #define  Queue_len    255  //队列长度   所有队列相同
*************************************************************/
u8 acc_queue_data(u8  num,char *buf)
{
	u16 ucLen = 0;
	u16 temp8; 
	ucLen = Get_queue_Length(num); //获取队列长度 
	if(ucLen == 0) //队列长度为空 
		{ 
      return 0; //不操作退出
    } 
		ucLen = QUEUE[num].queue_Data[QUEUE[num].queue_top][0]<<8 |QUEUE[num].queue_Data[QUEUE[num].queue_top][1]; //队列指针 = 结构体.数据[顶][0][1]
		
		
		
//	ucLen=length; //赋值需要取的字节长度
		buf[0]=(ucLen>>8)&0xFF;
		buf[1]=(ucLen)&0xFF;		
		
		for(temp8=0;temp8<ucLen;temp8++)
		    {
        buf[temp8+2]=QUEUE[num].queue_Data[QUEUE[num].queue_top][2+temp8]; //取出数据
        }
        QUEUE[num].queue_top++; //结构体队列.顶++


     if(QUEUE[num].queue_top >= Queue_depth) //判断如果顶 >= 消息深度
		 {
       QUEUE[num].queue_top = 0; //顶 赋值 0
		 }
     return 1;

}


