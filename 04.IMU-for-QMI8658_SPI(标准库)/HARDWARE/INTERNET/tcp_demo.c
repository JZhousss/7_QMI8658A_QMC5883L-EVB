#include "led.h"
#include <stdio.h>
#include <string.h>
#include "queue.h"
#include "usart.h"
#include "tcp_demo.h"
#include "W5500_conf.h"
#include "w5500.h"
#include "socket.h"
#include "24cxx.h"

#include "queue.h"
#include "data_queue.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "stdarg.h" 
#include "delay.h" 

#include "APP.h"
#include "OS.h"
///******************************************************************
//*任务名称:void do_tcp_client(void)
//*任务功能:有线连接数据接收任务
//*输入参数:无
//*输出参数:无
//*隶   属:W5500
//*作   者:张国春
//*执行时间:10ms
//          创建条件
//					        1.在APP.c中创建任务实体
//									2.在APP.h中声明任务
//									3.os.h中添加任务枚举
//									4.os.c中添加任务属性
//*创建时间: 2019.6.17
//*修改时间: 2021.9.7
//注释:  次函数为W5500联网函数  获取Socket 状态在不同状态下进行不同操作  0.5S
		 
//********************************************************************/
void do_tcp_client(void)
{	
  uint16 len=0;	
  uint16 cycles=0;	
	static u8  Connected_cs = 0;//无连接网络计数次
	static u8  Connected_cs1 = 0;//无连接网络计数次	
	static u8  Connected_cs2 = 0;//无连接网络计数次	
	static u8  Connected_cs3 = 0;//无连接网络计数次	
	static u8  Connected_cs4 = 0;//无连接网络计数次	
  /*-----定义一个200字节的缓存----*/
  uint8 buff[200]; 

	switch(getSn_SR(SOCK_TCPC))		 /*获取socket的状态    SOCK_TCPC           socket  1  */
	{
				case SOCK_CLOSED://---0X00--------------------------------------------------------------------------------/*socket处于关闭状态*/

				     if(Connected_cs >=120)//1分钟处于关闭状态下执行120周期进行一次任务调动
						  {    
		             if(EE_HB_T.Print_label == 1)//是否打印日志		
								  {									 
                    USART3_Send_Str("有线网络socket处于关闭状态\r\n");	
								  }
								  Connected_cs=0; //变量清零
						  }
				     else
						  {
						   Connected_cs++;//变量加加
						  }
							
						  socket(SOCK_TCPC,Sn_MR_TCP,local_port++,Sn_MR_ND);//端口初始化累加进行连接	
              LED_ST_T.TX_ST= 0;//关闭
				      LED_ST_T.WL_ST= 4;//关闭							
							
							if(EE_HB_T.Net_M==2)//模式为有线网络连接
							{  
				         EE_HB_T.reg=0;//取消注册完成标志
 						     TaskComps[REGISTERED_TASK].runstop=0;//  取消注册任务			
						     TaskComps[BUSSINESS_TASK].runstop=0;//停止任务包传送
						     TaskComps[WARNING_TASK].runstop=0;//停止预警任务
				         EE_HB_T.zhuant = 0;//变量置0 可再次进入								
							}	
				break;
				case SOCK_INIT://-0X13-----------------------------------------------------------------------------------/*socket处于初始化状态*/

				     if (Connected_cs1 >= 50) // 100mS周期 * 50 = 5000mS  5秒
						 {
						   connect(SOCK_TCPC,EE_HB_T.inter_ip,remote_port); /*socket连接服务器*/	
							 Connected_cs1=0;
							 Connected_cs4++;//连接次数累加
		           if(EE_HB_T.Print_label == 1)//是否打印日志		
								{									 
									USART3_Send_Str("有线网络socket处于初始化状态建立连接第");	
									USART3_Send_N16(Connected_cs4);
									USART3_Send_Str(" 次\r\n");
								}									 
						 }
						 else
						 {
						   Connected_cs1++;//进入socket次数累加
						 }							 
		
				      LED_ST_T.TX_ST= 0;//关闭
				      LED_ST_T.WL_ST= 4;//闪烁					 
 
						 if(EE_HB_T.Net_M==2)//模式为有线网络连接
							 { 
								EE_HB_T.reg=0;//取消注册完成标志				
								TaskComps[REGISTERED_TASK].runstop=0;//  取消注册任务			     
								TaskComps[BUSSINESS_TASK].runstop=0;//停止业务包传送								
								TaskComps[WARNING_TASK].runstop=0;//停止预警任务	
								EE_HB_T.zhuant = 0;//变量置0 可再次进入	

                if(Connected_cs4 >=5)//5次连接如果出现问题停止连接任务  5S周期 * 5 = 25S    25后秒如果还没有连接成功进入暂时休眠
								{
									Connected_cs4=0;//计数器清零									
									if(EE_HB_T.dormancy_fig >= 5)//小于5次  1个小时才能累加    5  10  20  40  80分钟
									{
									   EE_HB_T.dormancy_fig=1;//大于5次后从1开始
										 EE_HB_T.minute5 =0;//秒计数清零
									}
                 else
								 {
								   EE_HB_T.dormancy_fig++;//打开标志位进入暂时休眠 周期5分钟
								 }
								 
								 
								  TaskComps[INTEL_TASK].runstop=0;//停止网络连接任务	
									TaskComps[HEAR_TASK].runstop=0;//停止心跳任务
									
                 if(EE_HB_T.Print_label == 1)//是否打印日志		
									{	
										USART3_Send_Str("(网络)任务---进入休眠\r\n");
									}	
								} 
							 }
				break;
				case SOCK_ESTABLISHED://-0x17--------------------------------------------------------------------------- /*socket处于连接建立状态*/
					
							if(getSn_IR(SOCK_TCPC) & Sn_IR_CON)//连接正常
							  {
									setSn_IR(SOCK_TCPC, Sn_IR_CON);/*清除接收中断标志位*/
							  }
							len=getSn_RX_RSR(SOCK_TCPC);/*定义len为已接收数据的长度*/	

							if(len>0)
							{
										recv(SOCK_TCPC,buff,len);/*接收来自Server的数据*/
									 							
								    
                    for(cycles=0;cycles<len;cycles++)/*  此处需要改成为字节流处理   接收到的字节逐个存入缓存区 */ //	add_queue_data(W5500_QUEUE,(char*)buff,len);//将接收到的字节通过队列移动到APP层	
								      {
											   W_RingBuf_Write(buff[cycles]);//循环队列写入
											}
										len=0x00;//字节长度设置为0 								
							}	
							
							if(EE_HB_T.Net_M==2)//模式为有线网络连接
							{  
									if(EE_HB_T.reg==0  &&  EE_HB_T.zhuant==0)//注册没有成功
									{
											EE_HB_T.zhuant = 1;//变量置1 防止再次进入
											TaskComps[REGISTERED_TASK].runstop=1;//  注册任务开始运行	

											 if(EE_HB_T.Print_label == 1)//是否打印日志		
								       {	
										   	USART3_Send_Str("有线网络连接连接正常启动注册任务\r\n");
											 }
											EE_HB_T.zc_cs = 0;//注册次数清零
									}		
							    EE_HB_T.Connected_ok = 1;//有线联网正常
							}	
				break;
				case SOCK_CLOSE_WAIT://-0x1c------------------------------------------------------------------------------/*socket处于等待关闭状态*/
					
							   if(EE_HB_T.Net_M==2)//模式为有线网络连接
							     { 
										 
										 if(Connected_cs2 >=120)//1分钟处于关闭状态下执行120周期进行一次任务调动
											{    
												 if(EE_HB_T.Print_label == 1)//是否打印日志		
													{									 
														USART3_Send_Str("有线网络socket处于等待关闭状态\r\n");	
													}
													Connected_cs2=0; //变量清零
											}
										 else
											{
											 Connected_cs2++;//变量加加
											}									 
										 
										 
										LED_ST_T.TX_ST= 0;//关闭 
										LED_ST_T.WL_ST= 4;//关闭
										EE_HB_T.reg=0;//取消注册完成标志				
										TaskComps[REGISTERED_TASK].runstop=0;//  取消注册任务			     
										TaskComps[BUSSINESS_TASK].runstop=0;//停止任务包传送								
										TaskComps[WARNING_TASK].runstop=0;//停止预警任务	
				            EE_HB_T.zhuant = 0;//变量置0 可再次进入										 
									 } 		

							  close(SOCK_TCPC);//关闭网络
				break;
				default://-------------------------------------------------------------------------------------------/*socket处于其它状态*/				
							   if(EE_HB_T.Net_M==2)//模式为有线网络连接
							     { 
										 if(Connected_cs3 >=120)//1分钟处于关闭状态下执行120周期进行一次任务调动
											{    
												 if(EE_HB_T.Print_label == 1)//是否打印日志		
													{									 
														USART3_Send_Str("有线网络socket处于其它状态\r\n");	
													}
													Connected_cs3=0; //变量清零
											}
										 else
											{
											 Connected_cs3++;//变量加加
											}									 
                    LED_ST_T.TX_ST= 0;//关闭
				            LED_ST_T.WL_ST= 4;//关闭											
											
										EE_HB_T.reg=0;//取消注册完成标志				
										TaskComps[REGISTERED_TASK].runstop=0;//  取消注册任务			     
										TaskComps[BUSSINESS_TASK].runstop=0;//停止任务包传送								
										TaskComps[WARNING_TASK].runstop=0;//停止预警任务	
				            EE_HB_T.zhuant = 0;//变量置0 可再次进入										 
									 } 				
				break;

	}
}
//--------------------------------------TCP服务模式-------------------------------------------------

//void do_tcp_server(void)
//{	
//	uint16 len=0;  
//	switch(getSn_SR(SOCK_TCPS))											            	/*获取socket的状态*/
//	{
//		case SOCK_CLOSED:													                  /*socket处于关闭状态*/
//			socket(SOCK_TCPS ,Sn_MR_TCP,local_port,Sn_MR_ND);	        /*打开socket*/
//		  break;     
//    
//		case SOCK_INIT:														                  /*socket已初始化状态*/
//			listen(SOCK_TCPS);												                /*socket建立监听*/
//		  break;
//		
//		case SOCK_ESTABLISHED:												              /*socket处于连接建立状态*/
//		
//			if(getSn_IR(SOCK_TCPS) & Sn_IR_CON)
//			{
//				setSn_IR(SOCK_TCPS, Sn_IR_CON);								          /*清除接收中断标志位*/
//			}
//			len=getSn_RX_RSR(SOCK_TCPS);									            /*定义len为已接收数据的长度*/
//			if(len>0)
//			{
//				recv(SOCK_TCPS,buff,len);								              	/*接收来自Client的数据*/
//				buff[len]=0x00; 											                  /*添加字符串结束符*/
////				printf("%s\r\n",buff);
//				
////				USART3_Send_Str("服务器收到数据，且返回数据\r\n");
//				
//				send(SOCK_TCPS,buff,len);									              /*向Client发送数据*/
//		  }
//		  break;
//		
//		case SOCK_CLOSE_WAIT:												                /*socket处于等待关闭状态*/
//			close(SOCK_TCPS);
//		  break;
//	}
//}

