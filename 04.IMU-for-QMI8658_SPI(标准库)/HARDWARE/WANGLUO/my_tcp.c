#include <stdio.h>
#include <string.h>


#include "usart.h"
#include "RS485.h"
#include "led.h"

#include "my_tcp.h"
//#include "TMP_ADC.h"
#include "utility.h"

#include "OLED_I2C.h"
//#include "INT_X.h"
//#include "OUT_Y.h"
//#include "can.h"
//#include "24cxx.h"
//#include "step_motor.h"
//#include "TPIC6B595.h"
//#include "TLV56xx.H"
//#include "PWM.h"
//#include "LIN.h"

#include "W5500_conf.h"
#include "w5500.h"
#include "socket.h"
//
//定义一个2KB的缓存  写什么数据不用管
u8 buff[1024];	//接收缓冲2048

u8 TCP_INTER_FIG =0;//网络接收标识符


u8  INTERNET_SEND_A_BUFF[512]={0x52,0x41,0x44};//MCU--->PC 
                               



//u8 clcan=0xff; //记录上位机查询CAN0~10组寄存器
																
//u8 pcdata=0;
																
//u8 pc_mcu_can_no;	//记录电脑发给单片机查询CAN属性的编号 1-10  0~9的CAN接收属性														
	
//extern SZ_CAN_t SZ_CAN_T;//CAN设置结构体

//extern u8 CAN_Z;//CAN帧报告类型数据

//extern fs_can_t FS_CAN_T;//CAN发送结构体
//																
//extern can_chufa_t CAN_CF_T;	
//												
//extern u8 ERR_FIG[];//20个报警标志

																

/*****************************************************************************************************
		TCP Client函数。

******************************************************************************************************/
//volatile	static
 u16 tcp_ct = 0;//tcp状态

volatile	static u8 tcp_zt = 1;//tcp状态
//volatile	static u8 fasong_zt = 0;//tcp状态
//volatile	static

 u16 fasong_zt = 0;//tcp状态


void do_tcp_client(void)
{	
  uint16 len=0;	

	switch(getSn_SR(SOCK_TCPC))								  				         /*获取socket的状态*/
	{
		  //--------------------------------------------------socket处于关闭状态-----------------------------------------------------------------------------------------		
		  case SOCK_CLOSED:				 
			socket(SOCK_TCPC,Sn_MR_TCP,local_port++,Sn_MR_ND);
		  //printf("socket处于关闭状态\r\n");
//      OLED_CLS();//清屏	
//	    OLED_ShowStr(0,6,"socket->close",2);//显示
     
//	    fasong_zt =0;//关闭发送状态
			
			
		  break;
		   //--------------------------------------------------socket连接服务器状态-----------------------------------------------------------------------------------------
		  case SOCK_INIT:					 
			connect(SOCK_TCPC,remote_ip,remote_port);  	  //printf("socket连接服务器\r\n");             
//      OLED_CLS();//清屏	
//	    OLED_ShowStr(0,6,"socket->connect",2);//显示
			tcp_zt=1;//改变状态
			
//	    fasong_zt =0;//关闭发送状态			
			
		  break;
		
		  //--------------------------------------------------socket处于连接建立状态-----------------------------------------------------------------------------------------
		  case SOCK_ESTABLISHED: 	 
				
					if(getSn_IR(SOCK_TCPC) & Sn_IR_CON)
					{
						setSn_IR(SOCK_TCPC, Sn_IR_CON); //清除接收中断标志位
					}
					
	
					
          len = getSn_RX_RSR(SOCK_TCPC); 	 //定义len为已接收数据的长度 
					
          //TCP建立连接,将警告删除

					//状态改变--->显示	
					if(tcp_zt==1)
					{ 
						 tcp_zt=0;//改变状态
//             OLED_CLS();//清屏	
//	           OLED_ShowStr(0,6,"socket->set_ok",2);//显示							
						 WARNING_LED = 1;//警告灯熄灭
					}			
					
					
					

					
					
					if(fasong_zt>=1000)
					
					{
					

					

//					if(fasong_zt==1)//允许发送
//					{
//					
							//返回1  发送成功    0 失败
		//					send(SOCK_TCPC,INTERNET_SEND_A_BUFF,200);
							if(send(SOCK_TCPC,INTERNET_SEND_A_BUFF,200)==1)	   //向Server发送数据	
							{

								WARNING_LED = 0;//警告灯熄灭
							}
							else
							{
								
								WARNING_LED = 1;//警告灯熄灭
								
							}					
					
//					
//					}
					
					
					}
				else
				{
									fasong_zt ++;//打开
				
				
				}					
					
			

			
					if(len>=200)
					{
						//判断是否接受到数据----接收到数据后打开发送开关
//						fasong_zt =1;//打开
						
						recv(SOCK_TCPC,buff,len); 							   		         //接收来自Server的数据
						buff[len]=0x00;  									  //添加字符串结束符

  					TCP_INTER_FIG =1;//接收标志位(表示有接收到数据)
						

						
					}



		  break;
				
				
			//--------------------------------------------------关闭状态-----------------------------------------------------------------------------------------	
		  case SOCK_CLOSE_WAIT:  /*socket处于等待关闭状态*/
			     close(SOCK_TCPC);//关闭套接字(1)//printf("socket处于等待关闭状态\r\n");  
			     
//           OLED_CLS();//清屏	
//	         OLED_ShowStr(0,6,"socket->wait close",2);//显示		
			
			

		  break;
			
			//--------------------------------------------------其他状态-----------------------------------------------------------------------------------------
	    default: __nop();//其他状态  
			
			
			     

			     if(tcp_ct>=1000)
					 {
					 	reset_w5500();					            /*硬复位W5500*/
	          set_w5500_mac();                    /*配置MAC地址*/
            set_w5500_ip();                     /*配置IP地址*/
            socket_buf_init(txsize, rxsize);    /*初始化8个Socket的发送接收缓存大小*/
					  tcp_ct=0;
					 }
					 else
					 {
					   tcp_ct++;
					 
					 }
			
//			      fasong_zt =0;//关闭发送状态
           
			
//           OLED_CLS();//清屏	
//	         OLED_ShowStr(0,6,"socket->wait close",2);//显示 
		  break;			
			
			
			

	}
}












