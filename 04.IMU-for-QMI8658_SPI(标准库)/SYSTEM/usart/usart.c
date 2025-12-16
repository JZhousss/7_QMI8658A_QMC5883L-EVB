#include "sys.h"
#include "usart.h"	  
#include "queue.h"
#include "data_queue.h"
#include "utility.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>



/**************************************************************************************/

 



/**************************************************************************************/
//extern data_queue_t   DATA_QUEUE_T; //声明队列结构体(可多声明队列)

//data_queue_t   DATA_QUEUE_T; //声明结构体
//data_queue_t   DATA_QUEUE_A; //声明结构体

 
       





/**************************************************************************************
选择不同串口当做标志库函数使用


**************************************************************************************/



      

           
#if 1
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 

}; 


FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 
//重定义fputc函数 
int fputc(int ch, FILE *f)
{      
	while((USART3->SR&0X40)==0);//循环发送,直到发送完毕   
    USART3->DR = (u8) ch;      
	return ch;
}
#endif 





/**************************************************************************************/
 

/**************************************************************************************/
//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误


#if EN_USART1_RX   //如果使能了接收
   	
char USART1_RX_BUF[USART1_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.

u16 USART1_RX_STA=0;       //接收状态标记	  
  
void uart1_init(u32 bound){
  //GPIO端口设置
  GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|RCC_APB2Periph_GPIOA, ENABLE);	//使能USART1，GPIOA时钟
  
	//USART1_TX   GPIOA.9
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //PA.9
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.9
   
  //USART1_RX	  GPIOA.10初始化
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;//PA10
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.10  

  //Usart1 NVIC 配置
  NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2 ;//抢占优先级2
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//子优先级0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
  
   //USART 初始化设置

	USART_InitStructure.USART_BaudRate = bound;//串口波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

  USART_Init(USART1, &USART_InitStructure); //初始化串口1
  USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启串口接受中断
  
  USART_ITConfig(USART1, USART_IT_IDLE, ENABLE);//开启串口空闲中断  
  USART_Cmd(USART1, ENABLE);                    //使能串口1 

}


//------------------------------------------------------------------------------------------------------
//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误  
//在串口中断里面需要判断是哪个服务器发来的数据  有N种可能
                                           // 有服务器1发来的
                                           // 有服务器2发来的
                                           // 有服务器N发来的
                                           // 有服模块AT指令返回的

//串口1  有2个功能,在未进入透传,进入的是帧传送,进入透传后进行数据流解析



//-------------------------------------------------------------------------------------------------------
void USART1_IRQHandler(void)                	//串口1中断服务程序
{
	

} 
/*************************************************************/
void USART1_Send_Byte(unsigned char byte)
{
//          LED_XT=0;
          USART1->DR= byte ;
		      while((USART1->SR&0X40)==0)//等待发送完成 (有待完善)
	         {
					 
					 }
//          LED_XT=1;          
}
/*************************************************************
*函数名称:u8 USART3_Send_Str(u8 *str , u16 ci)
*任务功能:串口3发送一个字节函数
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
void USART1_Send_Str(char *str)
{	
		//当前状态为测试状态--就当串口用		
	  u16 fscs=0;
	  u16 ci;
	  USART_GetFlagStatus(USART1, USART_FLAG_TC);
	  ci = strlen(str);	
	  for(fscs=0;fscs<ci;fscs++)
	  {
		 USART1->DR= *str++ ;
		 while((USART1->SR&0X40)==0);//等待发送完成 (有待完善)
		}
}	



/*************************************************************
*函数名称:void USART1_Send_Byte(unsigned char byte)
*任务功能:串口1发送一个字节函数
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
//void USART1_Send_Byte(u8 byte)
//{
// 
//          USART1->DR= byte ;
//		      while((USART1->SR&0X40)==0);//等待发送完成 (有待完善)
//}

/*************************************************************
*函数名称:void USART1_Send_Byte_len(u8 *str , u16 ci)
*任务功能:串口1发送 
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
//void USART1_Send_Byte_len(u8 *str , u16 ci)
//{
//	  u16 fscs=0; 
//	
//	  for(fscs=0;fscs<ci;fscs++)
//	  {
//		 USART1->DR= *str++ ;
//		 while((USART1->SR&0X40)==0);//等待发送完成 (有待完善)

//		}	
// 
//}
 
#endif	
//------------------------------------------------------------------------------------------------------
//串口2中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误   

#if EN_USART2_RX   //如果使能了接收
	
char USART2_RX_BUF[USART2_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.

u16 USART2_RX_STA=0;       //接收状态标记	  
/*************************************************************
*函数名称:void uart2_init(u32 bound)     计量用
*任务功能:串口2初始化
*输入参数:无
*输出参数:无
*执行时间:
*创建时间: 2021.3.26
*************************************************************/
void uart2_init(u32 bound){
  //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;
	  USART_InitTypeDef USART_InitStructure;
	  NVIC_InitTypeDef NVIC_InitStructure;
	 
	
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2 , ENABLE ); 	//使能USART2
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA , ENABLE);//GPIOA时钟
	
	//USART2_TX   GPIOA.2
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; //PA.2
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
    GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.2
   
  //USART2_RX	  GPIOA.3初始化
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;//PA3
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.3
	


  //Usart2 NVIC 配置
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=6 ;//抢占优先级6
	  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//子优先级0
	  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	  NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
  
    //USART2 初始化设置

	  USART_InitStructure.USART_BaudRate = bound;//串口波特率
	  USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	  USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
		
//	  USART_InitStructure.USART_Parity = USART_Parity_Even;//偶校验位		
	  USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

    USART_Init(USART2, &USART_InitStructure); //初始化串口2
		
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);//开启串口接受中断
	  USART_ITConfig(USART2, USART_IT_IDLE, ENABLE);//开启串口空闲中断
 
    USART_Cmd(USART2, ENABLE);                    //使能串口2 
////    USART_Cmd(USART2, DISABLE);                    //使能串口2 
}

/*************************************************************
*函数名称:void USART2_IRQHandler(void)
*任务功能:串口2中断服务程序
*输入参数:无
*输出参数:接收到的数据放入数据队列中
*执行时间:串口空闲存入队列  接收中断保存数据
*创建时间: 2021.3.26
*************************************************************/
void USART2_IRQHandler(void)                	
	{
	volatile		u8 Res2, temp2 ;
 
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)  //接收中断
		 {
 
        USART2_RX_BUF[USART2_RX_STA++]=USART_ReceiveData(USART2);	//读取接收到的数据;	 
  
      } 		
	if(USART_GetITStatus(USART2, USART_IT_IDLE) != RESET)  //接收中断(接收到的是空闲中断  接收的数据放入队列中)    	
	   {
	       
	     temp2 = USART2->SR;//先读SR再读DR才能完成空闲中断的清零
	     temp2 = USART2->DR;
       //以上2步骤是为了清除空闲中断


			 
			 add_queue_data(HLW8032_QUEUE,USART2_RX_BUF,USART2_RX_STA);//(队列名称,载入缓存名称,载入个数 )(将数据写入队列)暂时写入1帧数据可变
			 
       memset(USART2_RX_BUF,0x00,USART2_RX_STA);//清除缓冲区
			 
			 USART2_RX_STA=0;//接收标志清零
 
	    }

	if(USART_GetFlagStatus(USART2,USART_FLAG_ORE)!= RESET)
		{
		  USART_ClearFlag(USART2,USART_FLAG_ORE); //读SR其实就是清除标志
		}	



} 
/*************************************************************
*函数名称:u8 USART2_Send_Byte(u8   Byte)
*任务功能:串口2发送1个字节
*输入参数:无
*输出参数:接收到的数据放入数据队列中
*执行时间:串口空闲存入队列  接收中断保存数据
*创建时间: 2021.3.26
*************************************************************/
void USART2_Send_Byte(u8 Byte)//串口2发送1个字节
{
          USART2->DR= Byte;
		      while((USART2->SR&0X40)==0);//等待发送完成 (有待完善)
}

/*************************************************************
*函数名称:void USART2_Send_Byte(unsigned char byte)
*任务功能:串口2发送一个字节函数
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
u8 USART2_Send_Str(u8 *str , u16 ci)
{	
				
	  u16 fscs=0;
 
	  for(fscs=0;fscs<ci;fscs++)
	  {
		 USART2->DR= *str++ ;
		 while((USART2->SR&0X40)==0);//等待发送完成 (有待完善)
		 
		
		}
	
	__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
	
   return 1;				
 	
        
}
 
#endif	
 


/************************************串口3************************************************/

#if EN_USART3_RX   //如果使能了接收
	
char USART3_RX_BUF[USART3_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.

u16 USART3_RX_STA=0;       //接收状态标记	 
  
/*************************************************************
*函数名称:void uart3_init(u32 bound)
*任务功能:串口3初始化
*输入参数:无
*输出参数:无
*创建时间: 2021.3.26
*************************************************************/
void uart3_init(u32 bound){
  //GPIO端口设置
	
    GPIO_InitTypeDef GPIO_InitStructure;
	  USART_InitTypeDef USART_InitStructure;
	  NVIC_InitTypeDef NVIC_InitStructure;
	
	    //重映射
	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC , ENABLE);//GPIOC时钟 ---串口3在	PC10    PC11

	  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//使能要映射IO模块	
	
	  GPIO_PinRemapConfig(GPIO_PartialRemap_USART3,ENABLE);	//注意:   自己也不理解     在使用串口3定义在  PC10和PC11引脚上   完全重映射是不正确的  需要改成部分映射
	  //GPIO_PinRemapConfig(GPIO_FullRemap_USART3,ENABLE); 
	
	  RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3 , ENABLE ); 	//使能USART3		
 
	//USART3_TX   GPIOC.10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; //PC.10
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
    GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化GPIOC.10
   
  //USART3_RX	  GPIOC.11初始化
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;//PC11
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
    GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化GPIOC.11
	 
	
//    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3 , ENABLE ); 	//使能USART3
//    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);//GPIOB时钟
//	
//	//USART2_TX   GPIOB.10
//    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; //PB.10
//    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
//    GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化GPIOB.10
//   
//  //USART2_RX	  GPIOB.11初始化
//    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;//PB11
//    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
//    GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化GPIOB.11	
		
		

  //Usart3 NVIC 配置
    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=7 ;//抢占优先级7
	  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//子优先级0
	  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	  NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
  
    //USART3 初始化设置


    USART_InitStructure.USART_BaudRate = bound;//串口波特率
  
	  USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	  USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
		
//	USART_InitStructure.USART_Parity = USART_Parity_Even;//偶校验位		
	  USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	  USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	  USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

    USART_Init(USART3, &USART_InitStructure); //初始化串口3
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启串口接受中断
	
	  USART_ITConfig(USART3, USART_IT_IDLE, ENABLE);//开启串口空闲中断
	
    USART_Cmd(USART3, ENABLE);                    //使能串口3
}
/*************************************************************
*函数名称:void USART3_IRQHandler(void)
*任务功能:串口3中断服务程序
*输入参数:无
*输出参数:接收到的数据放入数据队列中
*执行时间:串口空闲存入队列  接收中断保存数据
*创建时间: 2021.3.26
*************************************************************/
void USART3_IRQHandler(void)                	
	{
	volatile	u8  temp3;
		
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
		 {
        USART3_RX_BUF[USART3_RX_STA++]=USART_ReceiveData(USART3);	//读取接收到的数据;
      } 	
	if(USART_GetITStatus(USART3, USART_IT_IDLE) != RESET)  //接收中断(接收到的是空闲中断  接收的数据放入队列中)    	
	   {  
	     temp3 = USART3->SR;//先读SR再读DR才能完成空闲中断的清零
	     temp3 = USART3->DR;
       //以上2步骤是为了清除空闲中断

			 add_queue_data(UART485_QUEUE,USART3_RX_BUF,USART3_RX_STA);//(队列名称,载入缓存名称,载入个数 )(将数据写入队列)暂时写入1帧数据可变
		 
			 USART3_RX_STA=0;//接收标志清零			 
			 //清除接收缓存区 具体细节滞后再写
       //设置一个标志位表示串口2进入空闲		   
	    }
	if(USART_GetFlagStatus(USART3,USART_FLAG_ORE)==SET)
		{
		  USART_ClearFlag(USART3,USART_FLAG_ORE); //读SR其实就是清除标志
		}		
} 
/*************************************************************
*函数名称:void USART3_Send_Byte(unsigned char byte)
*任务功能:串口3发送一个字节函数
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
void USART3_Send_Byte(unsigned char byte)
{
//          LED_XT=0;
          USART3->DR= byte ;
		      while((USART3->SR&0X40)==0)//等待发送完成 (有待完善)
	         {
					 
					 }
//          LED_XT=1;          
}
/*************************************************************
*函数名称:u8 USART3_Send_Str(u8 *str , u16 ci)
*任务功能:串口3发送一个字节函数
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
void USART3_Send_Str(char *str)
{	
		//当前状态为测试状态--就当串口用		
	  u16 fscs=0;
	  u16 ci;
	  USART_GetFlagStatus(USART3, USART_FLAG_TC);
	  ci = strlen(str);	
	  for(fscs=0;fscs<ci;fscs++)
	  {
		 USART3->DR= *str++ ;
		 while((USART3->SR&0X40)==0);//等待发送完成 (有待完善)
		}
}
/*************************************************************
void USART3_Send_N16(u16 n)
*任务功能:串口3发送数字
*输入参数:unsigned char byte
*输出参数:0:表示发送完成  1:发送异常
*执行时间:11ms
          创建条件
					        1.在APP.c中创建任务实体
									2.在APP.h中声明任务
									3.os.h中添加任务枚举
									4.os.c中添加任务属性
*创建时间: 2019.6.17
*************************************************************/
void USART3_Send_N16(u32 n)
{	
	u8 str[10]={0};
  itoa(n,str,10);
	USART3_Send_Str((char*)str);//此处进行指针强行转换
}
#endif	

















