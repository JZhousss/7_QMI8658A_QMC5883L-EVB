#include "utility.h"
#include "delay.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include  <math.h>
#include <stdlib.h>
 
#include "types.h"

/**
*@brief	 	字符转转化为8位整型函数
*@param		str:要转化字符串， base:
*@return	num:返回转化后的整型数
*/
uint16 atoi16(char* str,uint16 base	)
{
  unsigned int num = 0;
  while (*str !=0)
          num = num * base + c2d(*str++);
  return num;
}

/**
*@brief	 	字符转转化为32位整型函数
*@param		str:要转化字符串， base:
*@return	num:返回转化后的整型数
*/
uint32 atoi32(char* str,uint16 base	)
{
  uint32 num = 0;
  while (*str !=0)
          num = num * base + c2d(*str++);
  return num;
}

/**
*@brief	 	整型数转化为字符串函数
*@param		n:要转化整数， str[10]:存放转化后的字符串  len：整型数长度
*@return	无
*/
void itoa(uint32 n,uint8 str[10], uint8 len)
{
  
  uint8 i=len-1;

  memset(str,0x20,len);
  do{
  str[i--]=n%10+'0';
  
 }while((n/=10)>0);

 return;
}


/**
*@brief	 	把字符串转化为十进制或十六进制数函数
*@param		str:要转化字符串， len：整型数长度
*@return	成功 - 1, 失败 - 0
*/
int validatoi(char* str, int base,int* ret)
{
  int c;
  char* tstr = str;
  if(str == 0 || *str == '\0') return 0;
  while(*tstr != '\0')
  {
    c = c2d(*tstr);
    if( c >= 0 && c < base) tstr++;
    else    return 0;
  }
  
  *ret = atoi16(str,base);
  return 1;
}

/**
*@brief	 	用新的字符去替换字符串中特殊的字符
*@param		str:替换后字符串，oldchar:特殊的字符，newchar：新的字符	
*@return	无
*/
void replacetochar(char * str,	char oldchar,char newchar	)
{
  int x;
  for (x = 0; str[x]; x++) 
    if (str[x] == oldchar) str[x] = newchar;	
}

/**
*@brief	 	把十进制数转化为字符型
*@param		c:要转化十进制数据
*@return	返回一个字符型数据
*/
char c2d(uint8 c	)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'a' && c <= 'f')
		return 10 + c -'a';
	if (c >= 'A' && c <= 'F')
		return 10 + c -'A';

	return (char)c;
}

/**
*@brief	 	16位字符高8位低8位转换
*@param		i:要转化的数据
*@return	转换后的数据
*/
uint16 swaps(uint16 i)
{
  uint16 ret=0;
  ret = (i & 0xFF) << 8;
  ret |= ((i >> 8)& 0xFF);
  return ret;	
}
/**
*@brief	 	32位字符高低位变换
*@param		i:要转化的数据
*@return	转换后的数据
*/
uint32 swapl(uint32 l)
{
  uint32 ret=0;
  ret = (l & 0xFF) << 24;
  ret |= ((l >> 8) & 0xFF) << 16;
  ret |= ((l >> 16) & 0xFF) << 8;
  ret |= ((l >> 24) & 0xFF);
  return ret;
}

/**
*@brief	 	字符串处理
*@param		src目标字符串 s1 s2操作字符串
*@return	无
*/
void mid(int8* src, int8* s1, int8* s2, int8* sub)
{
	int8* sub1;
	int8* sub2;
	uint16 n;

  sub1=strstr(src,s1);
  sub1+=strlen(s1);
  sub2=strstr(sub1,s2);
  n=sub2-sub1;
  strncpy(sub,sub1,n);
  sub[n]=0;
}

/**
*@brief	 	ip网络地址转换
*@param		adr：地址 ip：ip
*@return	无
*/
void inet_addr_(unsigned char* addr,unsigned char *ip)
{
	int i;
	char taddr[30];
	char * nexttok;
	char num;
	strcpy(taddr,(char *)addr);
	
	nexttok = taddr;
	for(i = 0; i < 4 ; i++)
	{
		nexttok = strtok(nexttok,".");
		if(nexttok[0] == '0' && nexttok[1] == 'x') num = atoi16(nexttok+2,0x10);
		else num = atoi16(nexttok,10);
		
		ip[i] = num;
		nexttok = NULL;
	}
}	
 
/**
*@brief	 	将32地址转化为十进制格式
*@param		addr:  要转化地址
*@return	返回十进制格式地址
*/
char* inet_ntoa(unsigned long addr)
{
	static char addr_str[32];
	memset(addr_str,0,32);
	sprintf(addr_str,"%d.%d.%d.%d",(int)(addr>>24 & 0xFF),(int)(addr>>16 & 0xFF),(int)(addr>>8 & 0xFF),(int)(addr & 0xFF));
	return addr_str;
}

/**
*@brief	 	将16地址转化为十进制格式
*@param		addr:  要转化地址
*@return	返回十进制格式地址
*/
char* inet_ntoa_pad(unsigned long addr)
{
	static char addr_str[16];
	memset(addr_str,0,16);
//	printf(addr_str,"%03d.%03d.%03d.%03d",(int)(addr>>24 & 0xFF),(int)(addr>>16 & 0xFF),(int)(addr>>8 & 0xFF),(int)(addr & 0xFF));
	return addr_str;
}
 
/**
*@brief	 	验证IP地址
*@param		ip addr
*@return	成功 - 1, 失败 - 0
*/
char verify_ip_address(char* src, uint8 * ip)
{
	int i;
	int tnum;
	char tsrc[50];
	char* tok = tsrc;
	
	strcpy(tsrc,src);
	
	for(i = 0; i < 4; i++)
	{
		tok = strtok(tok,".");
		if ( !tok ) return 0;
		if(tok[0] == '0' && tok[1] == 'x')
		{
			if(!validatoi(tok+2,0x10,&tnum)) return 0;
		}
		else if(!validatoi(tok,10,&tnum)) return 0;

		ip[i] = tnum;
		
		if(tnum < 0 || tnum > 255) return 0;
		tok = NULL;
	}
	return 1;	
}

/**
*@brief		将一个 主机模式的unsigned short型数据转换到大端模式的TCP/IP 网络字节格式的数据.
*@param		要转换的数据
*@return 	大端模式的数据
*/ 
uint16 htons( 
	uint16 hostshort	/**< A 16-bit number in host byte order.  */
	)
{
#if ( SYSTEM_ENDIAN == _ENDIAN_LITTLE_ )
	return swaps(hostshort);
#else
	return hostshort;
#endif		
}

/**
*@brief		将一个 主机模式的unsigned long型数据转换到大端模式的TCP/IP 网络字节格式的数据.
*@param		要转换的数据
*@return 	大端模式的数据
*/ 
unsigned long htonl(
	unsigned long hostlong		/**< hostshort  - A 32-bit number in host byte order.  */
	)
{
#if ( SYSTEM_ENDIAN == _ENDIAN_LITTLE_ )
	return swapl(hostlong);
#else
	return hostlong;
#endif	
}



/**
*@brief		将一个大端模式的TCP/IP 网络字节格式的数据转换到主机模式的unsigned short型数据
*@param		要转换的数据
*@return 	unsigned short模式的数据
*/ 
unsigned long ntohs(
	unsigned short netshort	/**< netshort - network odering 16bit value */
	)
{
#if ( SYSTEM_ENDIAN == _ENDIAN_LITTLE_ )	
	return htons(netshort);
#else
	return netshort;
#endif		
}


/**
*@brief		将一个大端模式的TCP/IP 网络字节格式的数据转换到主机模式的unsigned long型数据
*@param		要转换的数据
*@return 	unsigned long模式的数据
*/ 
unsigned long ntohl(unsigned long netlong)
{
#if ( SYSTEM_ENDIAN == _ENDIAN_LITTLE_ )
	return htonl(netlong);
#else
	return netlong;
#endif		
}



/**
*@brief		计算字符串校验值
*@param		要转换的数据
*@return 	校验值
*/ 
unsigned short checksum(
	unsigned char * src, 	/**< pointer to stream  */
	unsigned int len		/**< size of stream */
	)
{
	u_int sum, tsum, i, j;
	u_long lsum;

	j = len >> 1;

	lsum = 0;

	for (i = 0; i < j; i++) 
	{
		tsum = src[i * 2];
		tsum = tsum << 8;
		tsum += src[i * 2 + 1];
		lsum += tsum;
	}

	if (len % 2) 
	{
		tsum = src[i * 2];
		lsum += (tsum << 8);
	}


	sum = lsum;
	sum = ~(sum + (lsum >> 16));
	return (u_short) sum;	
}

/**
*@brief		检查地址是否批评
*@param		要转换的数据
*@return 	成功为1 失败为0
*/ 
u_char check_dest_in_local(u_long destip)
{
//	int i = 0;
//	u_char * pdestip = (u_char*)&destip;
//	for(i =0; i < 4; i++)
//	{
//		if((pdestip[i] & IINCHIP_READ(SUBR0+i)) != (IINCHIP_READ(SIPR0+i) & IINCHIP_READ(SUBR0+i)))//有些函数未包含进来
//			return 1;	// Remote
//	}
	return 0;
}

// 4个字节16进制  转 单精度浮点数
float HextoFloat(u32 val)
{

return *((float*)&val);

}

//单精度浮点数  转  4个字节16进制
//D->H
u32  FloattoHex(float val)
{
	float a=val;
	u32 result;
	result = *(u32*)&a;
	return result;
}

//消除字符串中的空格
void sitfun_XC(char *str,char *fstr)//消除字符串中的空格
{

	int i=0,j=0;//
	
	for(i=0;str[i]!='\0';i++)//判断字符串长度
	{
		if(str[i]!=' ' && str[i]!='+'&& str[i]!='#'&& str[i]!='*')//判断当前字符串是空格吗
		{
      fstr[j++]=str[i];			
		}
	}

} 


//消除字符串中的空格
void sitfun(char *str,char *fstr)//消除字符串中的空格
{

	int i=0,j=0;//
	
	for(i=0;str[i]!='\0';i++)//判断字符串长度
	{
		if(str[i]!=' ')//判断当前字符串是空格吗&& str[i]!='+'
		{
      fstr[j++]=str[i];			
		}
	}
} 

long long int DOB_HEX8(double m)//双精度转8字节
{
	double a=m;
	long long int result;
	result = *(long long int*)&a;
	return result;
}


long long int getS(int e,int m)
{
	
	int i;
    long long int s=e;
    for (i=1;i<m;i++)
    {
        s*=e;
    }
    return s;
}

double hex2double(unsigned char*p)//,double& result   8个字节转双精度   
{
    long long int a=0x0000000000000000;
	  long long int b;
	  int j;
	  int i;
		double v,y;
		long long int c	;
		long long int m;
		int s;
		int e	;

    a=a|p[0];
    a=(a<<8)|p[1];
    a=(a<<8)|p[2];
    a=(a<<8)|p[3];
    a=(a<<8)|p[4];
    a=(a<<8)|p[5];
    a=(a<<8)|p[6];
    a=(a<<8)|p[7];
    s=(a>>63)&0xFF;//获得符号位，1表示负数，0表示正数
    e=(a>>52)&0x7FF;
    e=e-1023;//获得指数
    m=a & 0xFFFFFFFFFFFFF|0x10000000000000;//获得底数
    //cout<<setiosflags(ios::uppercase)<<hex<<m<<endl;
    c=0;
    v=0.0;
		y=1.0;
    if (e>=0)//向右移动
    {
        c=(m>>(52-e))&0xFFFFFFFFFFFFFFFF;//获得整数的二进制
        b=0;
        for (i=0;i<52-e;i++)
        {
            b=(b<<1)|0x01;
        }
        b=b&m;//获得小数的二进制
        j=0;
        for (i=52-e-1;i>=0;i--)
        {
            j++;
            y=(double)(((b>>i)&0x01)*getS(2,j));
            if (y>0.0)
            {
                v+=1.0/y;
            }
        }
        v=c+v;
        if (s>0)
        {
            v=-v;
        }
    }
    else//向左移动
    {
        e=-e;
        c=m;
        j=0;
        for (i=52+e-1;i>=0;i--)
        {
            j++;
            y=(float)(((c>>i)&0x01)*getS(2,j));
            if (y>0.0)
            {
                v+=1.0/y;
            }
        }
        if (s>0)
        {
            v=-v;
        }
    }
//    result = v;
    return v;
}

//字符串查找*的位置
u8 searchxxx(char *STCR)
{
 	  u16 fscss=0;
	  u8 cii=0;
	  cii = strlen(STCR);	
	  for(fscss=0;fscss<cii;fscss++)
	  {
		 
			if(*STCR++ == '*')
			{
         break;
			}
		}  

   return		fscss;

}
//字符串查找$的位置
u8 search$(char *STCR)
{
 	  u16 fscss=0;
	  u8 cii=0;

	  cii = strlen(STCR);	

	
	  for(fscss=0;fscss<cii;fscss++)
	  {
		 
			if(*STCR++ == '$')
			{
         break;
			}

	 
		}  

   return		fscss;

}

char IntToHexChar(char c)
{
if (c > 9)
return (c + 55);
else
return (c + 0x30);
}

//从字符串中找出逗号
//STCR 需要查找的字符串
//len  查找长度
//dh   存放查找结果
void d_H(char *STCR , u8 len ,u8 *dh)
{
	u8 i;//变量
	u8 k=0;
	u8 j=0;	
  for(i=0;i<len;i++)//循环
	{
	  if(STCR[i]==0X2C)//找到逗号
		{
		 dh[1+(k++)]=i;//找到的逗号位置放入数组第一个
		 j++;
		}	
	}
  dh[0]=j;
}

/*======================字符串查找============
//参数1  输入要找的字符串
//参数2  要查找的字符串 
//返回   字符串2在字符串1的位置
//===========================================*/
//u8 sstr(char* p, char* n)
//{
//	//辅助变量
//	int i = 0;
//	int q = 0;	       
//	int k = 0;	
//	int j = 0;
//	int e = 0;	
//	u8 nj = 0;//最终返参数	
//	int	qt[200]={0};//保存找到的各个字符串位置
//	char dest[200];	
//	
// 
//	
//	k = strlen(p);//获取要查询的字符串长度
//	j = strlen(n);//获取已知查询的字符串长度
//	
//	//1 -------------- 找出第一个字符在字符串的所有位置里 保存在数组里
//	    for(i=0;i<k;i++)//循环要查找字符串长度次数,比如ABC123会循环6次
//	     {
//	       if(n[0] == p[i])//找到
//				 {
//				   qt[q] = i;//返回第一个
//					 q++;				 
//				 }
//				 else//找不到
//				 {
//				   qt[i] = 255;//返回第一个				 
//				 }
//	     }
//			 memset(dest,0x00,200);//清除缓冲区  保证下次没有问题
//   //2---------------找出底2个字符的位置,需要查看是不是在第一个字符的后面			 
//	     
//		if(q!=0)//找到数据
//		{
//			 for(e=0;e<q;e++)//从上次获取的第一个字符开始查找
//	      {	
//					 strncpy(dest,p+qt[e],j);//截取字符串
//					 if(strcmp(dest,n) == 0)
//					 {
//					    nj =qt[e]; 
//					    break;//退出此循环	
//					 }
//					else
//					{
//					    nj = 255;					
//					}
//	      }		
//		
//		}
//		else//没有找到头字符的任何1个
//		{
//		  nj = 255;	
//		
//		}

//	return nj;
//}

//
//


//获取加密后全球ID
u32 GetLockCode(void) {
    u32 stm32Id[3]={0};
    stm32Id[0]=*(vu32*)(0x1ffff7e8);
    stm32Id[1]=*(vu32*)(0x1ffff7ec);
    stm32Id[2]=*(vu32*)(0x1ffff7f0);
    return (stm32Id[0]>>1)+(stm32Id[1]>>2)+(stm32Id[2]>>3);
}

void reboot(void)
{
  pFunction Jump_To_Application;
  uint32 JumpAddress;
//  printf(" 系统重启中……\r\n");
  JumpAddress = *(vu32*) (0x00000004);
  Jump_To_Application = (pFunction) JumpAddress;
  Jump_To_Application();
}

u8 * g_strstr(u8 * str1, u8 * str2)
{
	u8 * p,* q, *r;
	while (*str1) {
		p = str1;
		q = str2;
		r = 0;
		if(*p == *q)
		{
			r = p;
			while ((*p) && (*q) && (*p  ==  *q)) {
				p ++;
				q ++;
			}
			if (0 == *q) {
				return r;
			}
		}
		str1 ++;
	}
	return 0;
}

u16 st_atoi(char *str1)
{
		u16 kf =0;	
		u8 k ;
	
		u16 f1 =0;	
		u16 f2 =0;	
		u16 f3 =0;	
		u16 f4 =0;	
		u16 f5 =0;	
	
	  k = strlen(str1);//获取要查询的字符串长度
    
		switch (k)
		{
			case 0:
				     kf= 0;
			
			break;
			case 1:
				     kf= st_to_nb(str1);//

			break;
			case 2:
			
	           f1 =	st_to_nb(str1);//	
	           f2 =	st_to_nb(str1+1);//
			
	           kf= f1*10 + f2;//				
			break;
			case 3:
	           f1 =	st_to_nb(str1);//	
	           f2 =	st_to_nb(str1+1);//
	           f3 =	st_to_nb(str1+2);//	

			
	           kf= (f1*100) +(f2*10) +f3;//					
			
			break;	
			case 4:
	           f1 =	st_to_nb(str1);//	
	           f2 =	st_to_nb(str1+1);//
	           f3 =	st_to_nb(str1+2);//	
	           f4 =	st_to_nb(str1+3);//	
			
	           kf= (f1*1000) +(f2*100) +(f3*10)+f4;//					
			
			break;
			case 5:
	           f1 =	st_to_nb(str1);//	
	           f2 =	st_to_nb(str1+1);//
	           f3 =	st_to_nb(str1+2);//	
	           f4 =	st_to_nb(str1+3);//	
	           f5 =	st_to_nb(str1+4);//	
			
	           kf= (f1*10000) +(f2*1000) +(f3*100)+(f4*10)+f5;//					
			
			break;	
			default:kf= 0;
			break;
		}
	
  return  kf;
}


u8  st_to_nb(char *ss)//字符转数字
{
  u8 f;
 
	switch (ss[0])
	{
		case 0X30: f=0;
			break;
		case 0X31: f=1;
			break;
		case 0X32: f=2;
			break;
		case 0X33: f=3;
			break;	
		case 0X34: f=4;
			break;	
		case 0X35: f=5;
			break;
		case 0X36: f=6;
			break;
		case 0X37: f=7;
			break;
		case 0X38: f=8;
			break;	
		case 0X39: f=9;
			break;	
		default:   f=0;
			break;
	}

	return  f;
}

u8 strn_n(char* intbuf,char* settbuf,char* outtbuf, uint16 buflen)
{
    //1  在intbuf找到  settbuf
	  //2  从settbuf后开始  截取buflen 放到outtbuf
	
	  u16 st_sn=0;//
	  u16 st_zhanfgdu=0;	
	  u16	i;
	
	  st_zhanfgdu = strlen(settbuf);
	  st_sn   = str_number(intbuf ,settbuf);//获取起始字符串在字串中的首个字符的位置
    
	  //截取的起始地址
	  //st_sn+st_zhanfgdu
	
	  if(st_sn!=65535)
		{
			for(i=0;i<buflen;i++)
			{
				outtbuf[i]=intbuf[(st_sn+st_zhanfgdu)+i];
			}
			return 1;
			
	  }
	
    return 0;
}

/* ******************************************************************
函数名称: u8 strn_n_t(char* intbuf,char* settbuf,char* set1tbuf)
函数功能: 截取2个字符串中间的字符串
参数输入:
参数输出:
返回参数:
函数隶属:
时间日期:
创建  者:
****************************************************************** */
u16 strn_n_t(char* intbuf,char* settbuf,char* set1tbuf,char* outbuf)
{
//找出intbuf里面的settbuf字串截取中间的字段放在outtbuf
  u16 st1_len; //字符串1在整个字符串中的位置
   
  u16	setst;//输入符串的长度	
	
  u16	setst1;//第1个字符串的长度
	
  u16	setst2;//第2个字符串的长度	
	

	u16  i=0;
	u16  j=0;//循环用
	u16  k=0;	
	u16  q=0;	
	u16  fan=65535;	
	
	setst = strlen(intbuf);//获取输入字符串的长度		
	
	setst1 = strlen(settbuf);//获取搜索字符串1长度
	
	setst2 = strlen(set1tbuf);//获取搜索字符串2长度	

  st1_len = str_number(intbuf ,settbuf);//找出第1个字符串的位置
	
	if(st1_len != 65535)//找到指定的字符串
	{

	  for(i=(st1_len + setst1);i<setst;i++)//总共要循环的次数
	   {	
 	     if(intbuf[i]==set1tbuf[0])//判断首个字节相等的位置
			  {      
			   for(j=0;j<setst2;j++)//再循环判断后面的几个字符串
				   {			
				    if(intbuf[i+j]==set1tbuf[j])//逐个对比
						  {
							 k++;  
							}	
					 }
					if(k==setst2)//所有的字符都依次找到
						{		
							for(q=0;q<i-(st1_len + setst1);q++)
							{
							   outbuf[q] = intbuf[st1_len + setst1+q];
							}
							fan = q;//退出循环
							return fan;  //跳出循环
				    }
					else
					 {
						  k= 0;
					    fan = 65535 ;
					 }					 
        }
			 
	   }
	
	
	}
	else//没有找到指定字符串
	{
	  fan = 65535 ;
	}
return fan;  //跳出循环	
}


/* ******************************************************************
函数名称: u16 get_str_len(char* intbuf)
函数功能: 查找字符串长度
参数输入:
参数输出:
返回参数:
函数隶属:
时间日期:
创建  者:
****************************************************************** */
u16 get_str_len(char  intbuf[])
{

	u16  i;

  for(i=0;i<65535;i++)
	{
			if(intbuf[i]==0)
			{
			  return i;  //跳出循环
			}
		
	}
 return 65535; 
}


/*
函数功能:  在字符串中找指定字符串   

参数1:整个字符串是输入
参数2:定位的字符串 

返回: 定位的字符串 在 整个字符串  中第一次出现的位置
*/

u16 str_number(char* s ,char *accept)
{               
   //
	 u16  ysn=0;//原字符串长度
	 u16  ssn=0;
	 u16  i=0;
	 u16  j=0;//循环用
	
	 u16 kkll= 0;
	
	
	 u16 	fan=65535;

   ysn = strlen(s);//获取字符串长度
	 ssn = strlen(accept);//获取搜索字符串长度
	
//   char *sipu;
	
	
	for(i=0;i<ysn;i++)//总共要循环的次数
	{
	    if(s[i]==accept[0])//判断首个字节相等的位置
			{
			   for(j=0;j<ssn;j++)//再循环判断后面的几个字符串
				   {
				    if(s[i+j]==accept[j])//逐个对比
						  {
							  kkll++;
							}						
				   }
					if(kkll==ssn)//所有的字符都依次找到
						{		
							fan = i;//退出循环
							return fan;  //跳出循环
				    }
					else
					 {
						  kkll= 0;
					    fan = 65535 ;
					 }						
			}
	}
return fan;  //跳出循环
}


//域名解析去掉多余的字符
void yuming_nc_cl(char *s ,char *accept)
{
  char i;
  char k=0;	
	for(i=0;i<30;i++)
	{
	  if(s[i]>=46 && s[i]<123)
		{
		 accept[k]=s[i];
		 k++;
		}
	}
}

//判断字符串中是否有大写英文字符
//成功返回1
//失败返回0
char  DXYEPD(char  *st)
{

	 u16  i=0;
	 u16  j=0;//循环用
	 u8   fn=0;//初始化为失败
   i = strlen(st);//获取字符串长度	
	
	
	for(j=0;j<i;j++)
	{
 
		if(st[j]>=65 && st[j]<=90)
		{
			fn =1;//表示找到
		  return fn;  //跳出循环
		}
		
	} 
return fn;
}


//判断字符串中是否有小写英文字符
//成功返回1
//失败返回0
char  XXYEPD(char  *st)
{

	 u16  i=0;
	 u16  j=0;//循环用
	 u8   fn=0;//初始化为失败
   i = strlen(st);//获取字符串长度	
	
	
	for(j=0;j<i;j++)
	{
 
		if(st[j]>=97 && st[j]<=122)
		{
			fn =1;//表示找到
		  return fn;  //跳出循环
		}
		
	} 
return fn;
}


//判断字符串中是否有数字字符
//成功返回1
//失败返回0
char  SZYEPD(char  *st)
{

	 u16  i=0;
	 u16  j=0;//循环用
	 u8   fn=0;//初始化为失败
   i = strlen(st);//获取字符串长度	
	
	
	for(j=0;j<i;j++)
	{
 
		if(st[j]>=48 && st[j]<=59)
		{
			fn =1;//表示找到
		  return fn;  //跳出循环
		}
		
	} 
return fn;
}


//判断字符串中是否有特殊字符
//成功返回1
//失败返回0
char  TSYEPD(char  *st)
{

	 u16  i=0;
	 u16  j=0;//循环用
	 u8   fn=0;//初始化为失败
   i = strlen(st);//获取字符串长度	
	
	
	for(j=0;j<i;j++)
	{
 
		if((st[j]>=33 && st[j]<=47) ||(st[j]>=58 && st[j]<=64)||(st[j]>=91 && st[j]<=96)||(st[j]>=123 && st[j]<=126))
		{
			fn =1;//表示找到
		  return fn;  //跳出循环
		}
		
	} 
return fn;
}



//判断2个字符串是否一致
//成功返回1
//失败返回0
char  STCMPR(char  st[] ,char  Qst[])
{

	 u16  i=0;
	 u16  k=0;
	
	 u16  j=0;//循环用
	 u8   fn=0;//初始化为失败
	
   i = strlen(st);//获取字符串长度	
   k = strlen(Qst);//获取字符串长度	


   if(i >= k)//i的字符长度大
	 {
			for(j=0;j<i;j++)
			{
				if(st[j]== Qst[j])
				{
					fn =1;//表示一致
				}
				else
				{
					fn =0;//表示不一致		
				}
			} 	 
	 }
	else//Qst更长
	{
	
			for(j=0;j<k;j++)
			{
				if(st[j]== Qst[j])
				{
					fn =1;//表示一致
				}
				else
				{
					fn =0;//表示不一致		
				}
			} 		
	}
return fn;
}






