#ifndef QSPI_w25q64_H
#define QSPI_w25q64_H

#include "stm32h7xx_hal.h"


/*----------------------------------------------- ���������� -------------------------------------------*/

#define QSPI_W25Qxx_OK           		0		// W25Qxxͨ������
#define W25Qxx_ERROR_INIT         		-1		// ��ʼ������
#define W25Qxx_ERROR_WriteEnable       -2		// дʹ�ܴ���
#define W25Qxx_ERROR_AUTOPOLLING       -3		// ��ѯ�ȴ���������Ӧ
#define W25Qxx_ERROR_Erase         		-4		// ��������
#define W25Qxx_ERROR_TRANSMIT         	-5		// �������
#define W25Qxx_ERROR_MemoryMapped		-6    // �ڴ�ӳ��ģʽ����

#define W25Qxx_CMD_EnableReset  		0x66		// ʹ�ܸ�λ
#define W25Qxx_CMD_ResetDevice   	0x99		// ��λ����
#define W25Qxx_CMD_JedecID 			0x9F		// JEDEC ID  
#define W25Qxx_CMD_WriteEnable		0X06		// дʹ��

#define W25Qxx_CMD_SectorErase 		0x20		// ����������4K�ֽڣ� �ο�����ʱ�� 45ms
#define W25Qxx_CMD_BlockErase_32K 	0x52		// �������  32K�ֽڣ��ο�����ʱ�� 120ms
#define W25Qxx_CMD_BlockErase_64K 	0xD8		// �������  64K�ֽڣ��ο�����ʱ�� 150ms
#define W25Qxx_CMD_ChipErase 			0xC7		// ��Ƭ�������ο�����ʱ�� 20S

#define W25Qxx_CMD_QuadInputPageProgram  	0x32  		// 1-1-4ģʽ��(1��ָ��1�ߵ�ַ4������)��ҳ���ָ��ο�д��ʱ�� 0.4ms 
#define W25Qxx_CMD_FastReadQuad_IO       	0xEB  		// 1-4-4ģʽ��(1��ָ��4�ߵ�ַ4������)�����ٶ�ȡָ��

#define W25Qxx_Status_REG1_BUSY  			0x01			// ��״̬�Ĵ���1�ĵ�0λ��ֻ������Busy��־λ�������ڲ���/д������/д����ʱ�ᱻ��1
#define W25Qxx_Status_REG1_WEL  				0x02			// ��״̬�Ĵ���1�ĵ�1λ��ֻ������WELдʹ�ܱ�־λ���ñ�־λΪ1ʱ��������Խ���д����

#define W25Qxx_PageSize       				256			// ҳ��С��256�ֽ�
#define W25Qxx_FlashSize       				0x800000		// W25Q64��С��8M�ֽ�
#define W25Qxx_ChipErase_TIMEOUT_MAX		200000U		// ��ʱ�ȴ�ʱ�䣬W25Q64��Ƭ�����������ʱ����100S
#define W25Qxx_Mem_Addr							0x90000000 	// �ڴ�ӳ��ģʽ�ĵ�ַ

// ================================
// W25Q512 Definitions
// ================================

// ----- Status Register 1 -----
#define W25Qxx_Status_REG1_BUSY             0x01	// Erase/Write In Progress (BUSY) – Status Onl
#define W25Qxx_Status_REG1_WEL              0x02	// Write Enable Latch (WEL) – Status Only

// ----- Status Register 2 -----
#define W25Qxx_Status_REG2_QE               0x02   // Quad Enable (QE) – Volatile/Non-Volatile Writable

// ----- Status Register 3 -----
#define W25Qxx_Status_REG3_ADS              0x01   // Current Address Mode (ADS) – Status Only
#define W25Qxx_Status_REG3_ADP              0x02   // Power-Up Address Mode (ADP) – Non-Volatile Writable

// ----- Commands (Standard / 4-Byte Address Mode) -----
#define W25Qxx_CMD_ReadStatus_REG1          0x05
#define W25Qxx_CMD_WriteStatus_REG1         0x01
#define W25Qxx_CMD_ReadStatus_REG2          0x35
#define W25Qxx_CMD_WriteStatus_REG2         0x31
#define W25Qxx_CMD_ReadStatus_REG3          0x15
#define W25Qxx_CMD_WriteStatus_REG3         0x11

#define W25Qxx_CMD_QuadPageProgram_4B       0x12   // Quad page program (4-byte address)
#define W25Qxx_CMD_SectorErase_4B           0x21   // 4KB erase (4-byte address)
#define W25Qxx_CMD_BlockErase_64K_4B        0xDC   // 64KB erase (4-byte address)
#define W25Qxx_CMD_FastReadQuad_IO_4B       0xEC   // Quad I/O fast read (4-byte address)
#define W25Qxx_CMD_Enter4ByteAddressMode    0xB7
#define W25Qxx_CMD_EnableReset              0x66
#define W25Qxx_CMD_ResetDevice              0x99
#define W25Qxx_CMD_JedecID                  0x9F
#define W25Qxx_CMD_QuadInputPageProgram_4B	0x34
// ----- Device ID & Geometry -----
#define W25Qxx_FLASH_ID                     0xEF4020   // JEDEC ID for W25Q512
#define W25Qxx_PageSize                     256
#define W25Qxx_SectorSize                   4096
#define W25Qxx_BlockSize                    65536
#define W25Qxx_TotalSize                    0x4000000  // 64 MB


/*----------------------------------------------- �������ú� ------------------------------------------*/

#define  QUADSPI_CLK_PIN							GPIO_PIN_2								// QUADSPI_CLK ����
#define	QUADSPI_CLK_PORT							GPIOB										// QUADSPI_CLK ���Ŷ˿�
#define	QUADSPI_CLK_AF								GPIO_AF9_QUADSPI						// QUADSPI_CLK IO�ڸ���
#define 	GPIO_QUADSPI_CLK_ENABLE      			__HAL_RCC_GPIOB_CLK_ENABLE()	 	// QUADSPI_CLK ����ʱ��

#define  QUADSPI_BK1_NCS_PIN						GPIO_PIN_6								// QUADSPI_BK1_NCS ����
#define	QUADSPI_BK1_NCS_PORT						GPIOB										// QUADSPI_BK1_NCS ���Ŷ˿�
#define	QUADSPI_BK1_NCS_AF						GPIO_AF10_QUADSPI						// QUADSPI_BK1_NCS IO�ڸ���
#define 	GPIO_QUADSPI_BK1_NCS_ENABLE        	__HAL_RCC_GPIOB_CLK_ENABLE()	 	// QUADSPI_BK1_NCS ����ʱ��

#define  QUADSPI_BK1_IO0_PIN						GPIO_PIN_8							// QUADSPI_BK1_IO0 ����
#define	QUADSPI_BK1_IO0_PORT						GPIOF									// QUADSPI_BK1_IO0 ���Ŷ˿�
#define	QUADSPI_BK1_IO0_AF						GPIO_AF10_QUADSPI						// QUADSPI_BK1_IO0 IO�ڸ���
#define 	GPIO_QUADSPI_BK1_IO0_ENABLE        	__HAL_RCC_GPIOF_CLK_ENABLE()	 	// QUADSPI_BK1_IO0 ����ʱ��

#define  QUADSPI_BK1_IO1_PIN						GPIO_PIN_9							// QUADSPI_BK1_IO1 ����
#define	QUADSPI_BK1_IO1_PORT						GPIOF									// QUADSPI_BK1_IO1 ���Ŷ˿�
#define	QUADSPI_BK1_IO1_AF						GPIO_AF10_QUADSPI						// QUADSPI_BK1_IO1 IO�ڸ���
#define 	GPIO_QUADSPI_BK1_IO1_ENABLE        	__HAL_RCC_GPIOF_CLK_ENABLE()	 	// QUADSPI_BK1_IO1 ����ʱ��

#define  QUADSPI_BK1_IO2_PIN						GPIO_PIN_7							// QUADSPI_BK1_IO2 ����
#define	QUADSPI_BK1_IO2_PORT						GPIOF									// QUADSPI_BK1_IO2 ���Ŷ˿�
#define	QUADSPI_BK1_IO2_AF						GPIO_AF9_QUADSPI						// QUADSPI_BK1_IO2 IO�ڸ���
#define 	GPIO_QUADSPI_BK1_IO2_ENABLE        	__HAL_RCC_GPIOF_CLK_ENABLE()	 	// QUADSPI_BK1_IO2 ����ʱ��

#define  QUADSPI_BK1_IO3_PIN						GPIO_PIN_6								// QUADSPI_BK1_IO3 ����
#define	QUADSPI_BK1_IO3_PORT						GPIOF										// QUADSPI_BK1_IO3 ���Ŷ˿�
#define	QUADSPI_BK1_IO3_AF						GPIO_AF9_QUADSPI						// QUADSPI_BK1_IO3 IO�ڸ���
#define 	GPIO_QUADSPI_BK1_IO3_ENABLE      	__HAL_RCC_GPIOF_CLK_ENABLE()	 	// QUADSPI_BK1_IO3 ����ʱ��


/*----------------------------------------------- �������� ---------------------------------------------------*/

int8_t	QSPI_W25Qxx_Init(void);						// W25Qxx��ʼ��
int8_t 	QSPI_W25Qxx_Reset(void);					// ��λ����
uint32_t QSPI_W25Qxx_ReadID(void);					// ��ȡ����ID
int8_t 	QSPI_W25Qxx_MemoryMappedMode(void);		// �����ڴ�ӳ��ģʽ
	
int8_t 	QSPI_W25Qxx_SectorErase(uint32_t SectorAddress);		// ����������4K�ֽڣ� �ο�����ʱ�� 45ms
int8_t 	QSPI_W25Qxx_BlockErase_32K (uint32_t SectorAddress);	// �������  32K�ֽڣ��ο�����ʱ�� 120ms
int8_t 	QSPI_W25Qxx_BlockErase_64K (uint32_t SectorAddress);	// �������  64K�ֽڣ��ο�����ʱ�� 150ms��ʵ��ʹ�ý���ʹ��64K������������ʱ�����
int8_t 	QSPI_W25Qxx_ChipErase (void);                         // ��Ƭ�������ο�����ʱ�� 20S

int8_t	QSPI_W25Qxx_WritePage(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite);	// ��ҳд�룬���256�ֽ�
int8_t	QSPI_W25Qxx_WriteBuffer(uint8_t* pData, uint32_t WriteAddr, uint32_t Size);				// д�����ݣ�����ܳ���flashоƬ�Ĵ�С
int8_t 	QSPI_W25Qxx_ReadBuffer(uint8_t* pBuffer, uint32_t ReadAddr, uint32_t NumByteToRead);	// ��ȡ���ݣ�����ܳ���flashоƬ�Ĵ�С

int8_t QSPI_W25Qxx_SetADP(void);
int8_t QSPI_W25Qxx_QuadEnable(void);

#endif // QSPI_w25q64_H 





