#include "myiic.h"
#include "delay.h"

/************************初始化IIC函数********************
*任务名称:void IIC_Init(void)
*任务功能:IIC初始化函数
*输入参数:无
*输出参数:无
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/ 
void IIC_Init(void)
{					     
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(	RCC_APB2Periph_GPIOB, ENABLE );	//使能GPIOB时钟
	   
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP ;   //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_SetBits(GPIOB,GPIO_Pin_6|GPIO_Pin_7); 	//PB6,PB7 输出高
}
/************************IIC产生IIC起始信号函数********************
*任务名称:void IIC_Start(void)
*任务功能:产生IIC起始信号
*输入参数:无
*输出参数:无
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/
void IIC_Start(void)//void i2c_Start(void)
{
	SDA_OUT();     //sda线输出
	IIC_SDA=1;	  	  
	IIC_SCL=1;
	delay_us(4);
 	IIC_SDA=0;//START:when CLK is high,DATA change form high to low 
	delay_us(4);
	IIC_SCL=0;//钳住I2C总线，准备发送或接收数据 
}	  
/************************IIC产生IIC停止信号函数********************
*任务名称:void IIC_Stop(void)
*任务功能:产生IIC停止信号
*输入参数:无
*输出参数:无
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/
void IIC_Stop(void)//void i2c_Stop(void)
{
	SDA_OUT();//sda线输出
	IIC_SCL=0;
	IIC_SDA=0;//STOP:when CLK is high DATA change form low to high
 	delay_us(4);
	IIC_SCL=1; 
	IIC_SDA=1;//发送I2C总线结束信号
	delay_us(4);							   	
}
/************************IIC等待应答信号到来函数********************
*任务名称:u8 IIC_Wait_Ack(void)
*任务功能:等待应答信号到来
*输入参数:无
*输出参数:
//返回值：1，接收应答失败
//        0，接收应答成功
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/
u8 IIC_Wait_Ack(void)//uint8_t i2c_WaitAck(void)
{
	u8 ucErrTime=0;
	SDA_IN();      //SDA设置为输入  
	IIC_SDA=1;delay_us(1);	   
	IIC_SCL=1;delay_us(1);	 
	while(READ_SDA)
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			IIC_Stop();
			return 1;
		}
	}
	IIC_SCL=0;//时钟输出0 	   
	return 0;  
} 
/************************IIC产生ACK应答函数********************
*任务名称:void IIC_Ack(void)
*任务功能:产生ACK应答
*输入参数:无
*输出参数:无
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/
void IIC_Ack(void)//void i2c_Ack(void)
{
	IIC_SCL=0;
	SDA_OUT();
	IIC_SDA=0;
	delay_us(2);
	IIC_SCL=1;
	delay_us(2);
	IIC_SCL=0;
}
/************************IIC不产生ACK应答函数********************
*任务名称:void IIC_NAck(void)
*任务功能:不产生ACK应答
*输入参数:无
*输出参数:无
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/	    
void IIC_NAck(void)//void i2c_NAck(void)
{
	IIC_SCL=0;
	SDA_OUT();
	IIC_SDA=1;
	delay_us(2);
	IIC_SCL=1;
	delay_us(2);
	IIC_SCL=0;
}	
/************************IIC发送一个字节函数********************
*任务名称:void IIC_Send_Byte(u8 txd)
*任务功能:IIC发送一个字节
*输入参数:无
*输出参数:无
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/	  
void IIC_Send_Byte(u8 txd)//void i2c_SendByte(uint8_t _ucByte)
{                        
    u8 t;   
	SDA_OUT(); 	    
    IIC_SCL=0;//拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {              
        //IIC_SDA=(txd&0x80)>>7;
		if((txd&0x80)>>7)
			IIC_SDA=1;
		else
			IIC_SDA=0;
		txd<<=1; 	  
		delay_us(2);   //对TEA5767这三个延时都是必须的
		IIC_SCL=1;
		delay_us(2); 
		IIC_SCL=0;	
		delay_us(2);
    }	 
} 
/************************读1个字节，ack=1时，发送ACK，ack=0，发送nACK函数****
*任务名称:u8 IIC_Read_Byte(unsigned char ack)
*任务功能:读1个字节，ack=1时，发送ACK，ack=0，发送nACK
*输入参数:unsigned char ack
*输出参数:u8
*隶   属:EEPROM
*作   者:张国春
*执行时间: 
          创建条件
                 无
*创建时间: 2020.7.30
*************************************************************/	  
u8 IIC_Read_Byte(unsigned char ack)//uint8_t i2c_ReadByte(void)
{
	unsigned char i,receive=0;
	SDA_IN();//SDA设置为输入
    for(i=0;i<8;i++ )
	{
        IIC_SCL=0; 
        delay_us(2);
		IIC_SCL=1;
        receive<<=1;
        if(READ_SDA)receive++;   
		delay_us(1); 
    }					 
    if (!ack)
        IIC_NAck();//发送nACK
    else
        IIC_Ack(); //发送ACK   
    return receive;
}


/************************************************************************************
*	函 数 名: i2c_CheckDevice
*	功能说明: 检测I2C总线设备，CPU向发送设备地址，然后读取设备应答来判断该设备是否存在
*	形    参：_Address：设备的I2C总线地址
*	返 回 值: 返回值 0 表示正确， 返回1表示未探测到
************************************************************************************/
u8 IIC_CheckDevice(uint8_t _Address)
{
	u8 ucAck;

	SDA_OUT(); 		/* 配置GPIO */

	IIC_Start();		/* 发送启动信号 */

	/* 发送设备地址+读写控制bit（0 = w， 1 = r) bit7 先传 */
	IIC_Send_Byte(_Address | I2C_WR);
	ucAck = IIC_Wait_Ack();	/* 检测设备的ACK应答 */
          
	IIC_Stop();			/* 发送停止信号 */

	return ucAck;
}

























