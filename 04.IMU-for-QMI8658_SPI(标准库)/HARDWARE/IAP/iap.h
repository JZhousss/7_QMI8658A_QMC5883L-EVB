#ifndef __IAP_H
#define __IAP_H	 
#include "sys.h"

 

//X输入点结构体
typedef struct
	{
	  u16  iap_d_B;//总包数
	  u16  iap_d_b;//当前包数		
		u16	 iap_data[256];//声明一个缓存升级包数据缓存
	  u16	 b_len;	//当前包字节长度
		u16  q_len;	//前一包字节长度
		u8	 data_add;//数据校验和	
		u32	 iap_blen;//写入地址	
		
		u32	 iap_blen_2;	//临时用	
	}IAP ;


extern IAP    IAP_T;//声明外部可以调用

 
 
typedef  void (*iapfun)(void);				//定义一个函数类型的参数.
	
	
#define FLASH_APP0_ADDR		0x08000000  	//第0个应用程序起始地址(存放在FLASH)
#define FLASH_APP1_ADDR		0x08010000  	//第1个应用程序起始地址(存放在FLASH)
 
	
	
	
											//保留0X08000000~0X0800FFFF的空间为IAP使用

void iap_load_app(u32 appxaddr);			//执行flash里面的app程序
void iap_load_appsram(u32 appxaddr);		//执行sram里面的app程序
void iap_write_appbin(u32 appxaddr,u8 *appbuf,u32 applen);	//在指定地址开始,写入bin
 
	
 
uint16_t crc16bitbybit(uint8_t *ptr, uint16_t len);	//modbus_crc
		 				    
#endif



