/**
 * 
 *  @file    kSerial.h
 *  @author  KitSprout
 *  @date    22-Apr-2018
 *  @brief   
 * 
 */

/* Define to prevent recursive inclusion ---------------------------------------------------*/
#ifndef __KSERIAL_H
#define __KSERIAL_H

#ifdef __cplusplus
  extern "C" {
#endif

/* Includes --------------------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Define ----------------------------------------------------------------------------------*/
#define KSERIAL_SEND_ENABLE   (1U)
#define KSERIAL_RECV_ENABLE   (1U)

/* Macro -----------------------------------------------------------------------------------*/
/* Typedef ---------------------------------------------------------------------------------*/
typedef enum {
  KS_OK       = 0U,
  KS_ERROR    = 1U,
  KS_BUSY     = 2U,
  KS_TIMEOUT  = 3U
} KS_StatusTypeDef;

typedef enum {
  KS_NTYPE = 0x00,  /* 8'b 0000 0000 */
  KS_I8    = 0x11,  /* 8'b 0001 0001 */
  KS_I16   = 0x12,  /* 8'b 0001 0010 */
  KS_I32   = 0x14,  /* 8'b 0001 0100 */
  KS_I64   = 0x18,  /* 8'b 0001 1000 */
  KS_U8    = 0x21,  /* 8'b 0010 0001 */
  KS_U16   = 0x22,  /* 8'b 0010 0010 */
  KS_U32   = 0x24,  /* 8'b 0010 0100 */
  KS_U64   = 0x28,  /* 8'b 0010 1000 */
  KS_F32   = 0x44,  /* 8'b 0100 0100 */
  KS_F64   = 0x48,  /* 8'b 0100 1000 */
} KSUnit_t;

/* Extern ----------------------------------------------------------------------------------*/
/* Functions -------------------------------------------------------------------------------*/
//void      kSerial_SetSendFunction( uint32_t (*fptr)(uint8_t *, uint32_t) );
//void      kSerial_SetRecvByteFunction( uint8_t (*fptr)(void) );

uint32_t  kSerial_Check( uint8_t *packet, void *param, uint16_t *lens, uint8_t *type );
uint32_t  kSerial_Pack( uint8_t *packet, void *param, void *data, const uint16_t lens, const uint8_t type );
uint32_t  kSerial_Unpack( uint8_t *packet, void *param, void *data, uint16_t *lens, uint8_t *type );
uint32_t  kSerial_SendPacket( void *param, void *data, const uint16_t lens, const uint8_t type );
uint32_t  kSerial_RecvPacket( void *param, void *data, uint16_t *lens, uint8_t *type );
uint16_t  kSerial_GetPacketDataLens( uint16_t lens, uint8_t type );

#ifdef __cplusplus
}
#endif

#endif

/*************************************** END OF FILE ****************************************/
