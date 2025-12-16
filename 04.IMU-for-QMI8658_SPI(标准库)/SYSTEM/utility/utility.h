#ifndef _UTILITY_H
#define _UTILITY_H
#include "stdio.h"
#include "types.h"
#include "stm32f10x.h"


typedef  void (*pFunction)(void);


uint16 atoi16(char* str,uint16 base); 			/* Convert a string to integer number */
uint32 atoi32(char* str,uint16 base); 			/* Convert a string to integer number */
void itoa(uint32 n,uint8* str, uint8 len);
int validatoi(char* str, int base, int* ret); 		/* Verify character string and Convert it to (hexa-)decimal. */
char c2d(u_char c); 					/* Convert a character to HEX */

uint16 swaps(uint16 i);
uint32 swapl(uint32 l);

void replacetochar(char * str, char oldchar, char newchar);

void mid(int8* src, int8* s1, int8* s2, int8* sub);
void inet_addr_(unsigned char* addr,unsigned char *ip);


char* inet_ntoa(unsigned long addr);			/* Convert 32bit Address into Dotted Decimal Format */
char* inet_ntoa_pad(unsigned long addr);

uint32 inet_addr(unsigned char* addr);		/* Converts a string containing an (Ipv4) Internet Protocol decimal dotted address into a 32bit address */

char verify_ip_address(char* src, uint8 * ip);/* Verify dotted notation IP address string */

uint16 htons( unsigned short hostshort);	/* htons function converts a unsigned short from host to TCP/IP network byte order (which is big-endian).*/

uint32 htonl(unsigned long hostlong);		/* htonl function converts a unsigned long from host to TCP/IP network byte order (which is big-endian). */

uint32 ntohs(unsigned short netshort);		/* ntohs function converts a unsigned short from TCP/IP network byte order to host byte order (which is little-endian on Intel processors). */

uint32 ntohl(unsigned long netlong);		/* ntohl function converts a u_long from TCP/IP network order to host byte order (which is little-endian on Intel processors). */

uint16 checksum(unsigned char * src, unsigned int len);		/* Calculate checksum of a stream */

uint8 check_dest_in_local(u_long destip);			/* Check Destination in local or remote */


float HextoFloat(u32 val);

u32   FloattoHex(float val);

void sitfun(char *str,char *fstr);//消除字符串中的空格;//消除字符串中的空格


void sitfun_XC(char *str,char *fstr);//消除字符串中的空格(区域)

long long int getS(int e,int m);


double hex2double(unsigned char*p);


long long int DOB_HEX8(double m);//双精度转8字节


char *double_to_string(double d, int decimal);


u32 GetLockCode(void);//获取MCU   ID

u8 searchxxx(char *STCR);

u8 search$(char *STCR);

char IntToHexChar(char c);

void d_H(char *STCR , u8 len ,u8 *dh);

void reboot(void);
 

//u8 sstr(char *p, char *n);//寻找字符串
//u8 sstr(char* p, char* n);//寻找字符串


u8 * g_strstr(u8 * str1, u8 * str2);



u8  st_to_nb(char *ss);//1个字符转数字

u16 st_atoi(char *str1);//字符转数字 最大65535

u8 strn_n(char* intbuf,char* settbuf,char* outtbuf, uint16 buflen);

u16 strn_n_t(char* intbuf,char* settbuf,char* set1tbuf,char* outbuf);

u16 get_str_len(char  intbuf[]);//查字符串长度

u16 str_number(char *s ,char *accept);//在字符串中找指定字符串 


void yuming_nc_cl(char *s ,char *accept);

char  DXYEPD(char  *st);//查大写英文字母


char  XXYEPD(char  *st);//查小写英文字母


char  SZYEPD(char  *st);//判断字符串中是否有数字字符

char  TSYEPD(char  *st);//判断字符串中是否有特殊字符

char  STCMPR(char  st[] ,char  Qst[]);//判断2个字符串是否一致

#endif
