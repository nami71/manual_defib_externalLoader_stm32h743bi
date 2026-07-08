/****
	***********************************************************************************************************************************************************************************
	*	@file  	qspi_w25q64.c
	*	@version V1.0
	*  @date    2022-7-12
	*	@author  ���ͿƼ�
	*	@brief   QSPI����W25Qxx��غ������ṩ�Ķ�д������ʹ��HAL�⺯��ֱ�Ӳ���
   ************************************************************************************************************************************************************************************
   *  @description
	*

	*
>>>>> �ļ�˵����
	*
	*  1.���̲ο��ڹٷ������ļ� stm32h743i_eval_qspi.c
	*	2.����ʹ�õ��� QUADSPI_BK1
	*	3.�ṩ�Ķ�д������ʹ��HAL�⺯��ֱ�Ӳ�����û���õ�DMA���ж�
	*	4.Ĭ������QSPI����ʱ��Ϊ120M
	*
>>>>> ��Ҫ˵����
	*
	*	1.W25QXX�Ĳ���ʱ�����޶���!!! �ֲ�����ĵ��Ͳο�ֵΪ: 4K-45ms, 32K-120ms ,64K-150ms,��Ƭ����20S
	*
	*	2.W25QXX��д��ʱ�����޶���!!! �ֲ�����ĵ��Ͳο�ֵΪ: 256�ֽ�-0.4ms��Ҳ���� 1M�ֽ�/s ��ʵ������600K�ֽ�/s���ң�
	*
	*	3.���ʹ�ÿ⺯��ֱ�Ӷ�ȡ����ô�Ƿ�ʹ��DMA���Ƿ���Cache�����������Ż��ȼ��Լ����ݴ洢����λ��(�ڲ� TCM SRAM ���� AXI SRAM)����Ӱ���ȡ���ٶ�
	*
	*	4.���ʹ���ڴ�ӳ��ģʽ�����ȡ����ֻ��QSPI������ʱ���Լ��Ƿ���Cache�й�
	*
	*	5.ʹ�ÿ⺯������ֱ�Ӷ�ȡ��keil�汾5.30��������AC6.14������ȼ�Oz image size����ȡ�ٶ�Ϊ 7M�ֽ�/S �����ݷ���TCM SRAM ���� AXI SRAM  
	*    ���ǲ��Ľ������ΪCPUֱ�ӷ�������Ĵ�����Ч�ʺܵͣ�ֱ��ʹ��HAL����ж�ȡ�Ļ����ٶȺ���
	*
	*	6.���ʹ��MDMA���ж�ȡ�����Դﵽ 58M�ֽ�/S��ʹ���ڴ�ӳ��ģʽ�Ļ����������Դﵽ����ʱ�ӵ�ȫ�٣�62.14M/s (133MHzʱ����)
	*
	*  7.W25Q64JV ���������������Ƶ��Ϊ133MHz��750��QSPI�������Ƶ��Ҳ��133MHz �����Ƕ���HAL�⺯��ֱ�Ӷ�ȡ���ԣ�����ʱ�ӳ���15M�Ѿ���������������
	*
	*	8.�����ڴ�ӳ��ģʽֱ�Ӷ�ȡ���ԣ�����ʱ�ӳ���127.5M�Ѿ�������������������ΪQSPI�ں�ʱ������޶�Ϊ250M�����Խ���ʵ��QSPI����ʱ�Ӳ�Ҫ����125M��
	*	  �����ʱ��������ο� SystemClock_Config ����
	*
	*	9.ʵ��ʹ���У������ݱȽϴ�ʱ������ʹ��64K����32K����������ʱ���4K������	
	*
	**************************************************************************************************************************************************************************************FANKE*****
***/

#include "qspi_w25q64.h"

QSPI_HandleTypeDef hqspi;	// ����QSPI��������ﱣ��ʹ��cubeMX���ɵı��������������û��ο�����ֲ

/*************************************************************************************************
*	�� �� ��: HAL_QSPI_MspInit
*	��ڲ���: hqspi - QSPI_HandleTypeDef����ı���������ʾ�����QSPI���
*	�� �� ֵ: ��
*	��������: QSPI���ų�ʼ������
*	˵    ��: �ú����ᱻ	MX_QUADSPI_Init ��������	
*************************************************************************************************/

void HAL_QSPI_MspInit(QSPI_HandleTypeDef* hqspi)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	if(hqspi->Instance==QUADSPI)
	{
		__HAL_RCC_QSPI_CLK_ENABLE();		// ʹ��QSPIʱ��

		__HAL_RCC_QSPI_FORCE_RESET();		// ��λQSPI
		__HAL_RCC_QSPI_RELEASE_RESET();		

		/* QUADSPI clock enable */
		__HAL_RCC_QSPI_CLK_ENABLE();

		__HAL_RCC_GPIOH_CLK_ENABLE();
		__HAL_RCC_GPIOB_CLK_ENABLE();
		__HAL_RCC_GPIOC_CLK_ENABLE();
		__HAL_RCC_GPIOG_CLK_ENABLE();
		/**QUADSPI GPIO Configuration
		PH2     ------> QUADSPI_BK2_IO0
		PH3     ------> QUADSPI_BK2_IO1
		PB2     ------> QUADSPI_CLK
		PC11     ------> QUADSPI_BK2_NCS
		PG9     ------> QUADSPI_BK2_IO2
		PG14     ------> QUADSPI_BK2_IO3
		*/
		GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3;
		GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
		HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = GPIO_PIN_2;
		GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = GPIO_PIN_11;
		GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
		HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_14;
		GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		GPIO_InitStruct.Alternate = GPIO_AF9_QUADSPI;
		HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);
	}
}

/*************************************************************************************************
*	�� �� ��: MX_QUADSPI_Init
*	��ڲ���: ��
*	�� �� ֵ: ��
*	��������: ��ʼ�� QSPI ����
*	˵    ��: ��	
**************************************************************************************************/

void MX_QUADSPI_Init(void)
{

	__HAL_RCC_QSPI_FORCE_RESET();		// ��λQSPI
	__HAL_RCC_QSPI_RELEASE_RESET();		
	
/*��ĳЩ���ϣ��������������㷨ʱ����Ҫ�ֶ��������Ȳ���������Ṥ��������*/	
	uint32_t i;
	char *p;

	/* �˴��ο��������Ĵ��룬��ҿ���ȥѧϰ�������Ľ̳̣��ǳ�רҵ */
	p = (char *)&hqspi;
	for (i = 0; i < sizeof(hqspi); i++)
	{
		*p++ = 0;
	}	
	hqspi.Instance  = QUADSPI;   
	HAL_QSPI_DeInit(&hqspi) ;		// ��λQSPI
/********************/	
	
	hqspi.Instance = QUADSPI;

	HAL_QSPI_DeInit(&hqspi);

	hqspi.Init.ClockPrescaler = 7;
	hqspi.Init.FifoThreshold = 32;
	hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_HALFCYCLE;
	hqspi.Init.FlashSize = 25;
	hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_2_CYCLE;
	hqspi.Init.ClockMode = QSPI_CLOCK_MODE_3;
	hqspi.Init.FlashID = QSPI_FLASH_ID_2;
	hqspi.Init.DualFlash = QSPI_DUALFLASH_DISABLE;
	HAL_QSPI_Init(&hqspi);
}
 
/*************************************************************************************************
*	�� �� ��: QSPI_W25Qxx_Init
*	��ڲ���: ��
*	�� �� ֵ: QSPI_W25Qxx_OK - ��ʼ���ɹ���W25Qxx_ERROR_INIT - ��ʼ������
*	��������: ��ʼ�� QSPI ���ã���ȡW25Q64ID
*	˵    ��: ��	
*************************************************************************************************/

int8_t QSPI_W25Qxx_Init(void)
{
//	uint32_t	Device_ID;	// ����ID
	
	MX_QUADSPI_Init();							// ��ʼ�� QSPI ����
	QSPI_W25Qxx_QuadEnable();
	QSPI_W25Qxx_SetADP();
	//QSPI_W25Qxx_Reset();							// ��λ����

//	Device_ID = QSPI_W25Qxx_ReadID(); 		// ��ȡ����ID
//	
//	if( Device_ID == W25Qxx_FLASH_ID )		// ����ƥ��
//	{
////		printf ("W25Q64 OK,flash ID:%X\r\n",Device_ID);		// ��ʼ���ɹ�
//		return QSPI_W25Qxx_OK;			// ���سɹ���־		
//	}
//	else
//	{
////		printf ("W25Q64 ERROR!!!!!  ID:%X\r\n",Device_ID);	// ��ʼ��ʧ��	
//		return W25Qxx_ERROR_INIT;		// ���ش����־
//	}	
	return QSPI_W25Qxx_OK;			// ���سɹ���־		
}

/*************************************************************************************************
*	�� �� ��: QSPI_W25Qxx_AutoPollingMemReady
*	��ڲ���: ��
*	�� �� ֵ: QSPI_W25Qxx_OK - ͨ������������W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*	��������: ʹ���Զ���ѯ��־��ѯ���ȴ�ͨ�Ž���
*	˵    ��: ÿһ��ͨ�Ŷ�Ӧ�õ��ôκ������ȴ�ͨ�Ž������������Ĳ���	
**************************************************************************************************/

int8_t QSPI_W25Qxx_AutoPollingMemReady(void)
{
	QSPI_CommandTypeDef     s_command;	   // QSPI��������
	QSPI_AutoPollingTypeDef s_config;		// ��ѯ�Ƚ�������ò���

	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;			// 1��ָ��ģʽ
	s_command.AddressMode       = QSPI_ADDRESS_NONE;					// �޵�ַģʽ
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;			//	�޽����ֽ� 
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;	     	 	// ��ֹDDRģʽ
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;	   	// DDRģʽ�������ӳ٣������ò���
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;	   	//	ÿ�δ������ݶ�����ָ��	
	s_command.DataMode          = QSPI_DATA_1_LINE;						// 1������ģʽ
	s_command.DummyCycles       = 0;											//	�����ڸ���
	s_command.Instruction       = W25Qxx_CMD_ReadStatus_REG1;	   // ��״̬��Ϣ�Ĵ���
	s_command.NbData = 1;   // Add this line before HAL_QSPI_AutoPolling
												
// ��ͣ�Ĳ�ѯ W25Qxx_CMD_ReadStatus_REG1 �Ĵ���������ȡ����״̬�ֽ��е� W25Qxx_Status_REG1_BUSY ��ͣ����0���Ƚ�
// ��״̬�Ĵ���1�ĵ�0λ��ֻ������Busy��־λ�������ڲ���/д������/д����ʱ�ᱻ��1�����л�ͨ�Ž���Ϊ0
	
	s_config.Match           = 0;   									//	ƥ��ֵ
	s_config.MatchMode       = QSPI_MATCH_MODE_AND;	      	//	������
	s_config.Interval        = 0x10;	                     	//	��ѯ���
	s_config.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;	// �Զ�ֹͣģʽ
	s_config.StatusBytesSize = 1;	                        	//	״̬�ֽ���
	s_config.Mask            = W25Qxx_Status_REG1_BUSY;	   // ������ѯģʽ�½��յ�״̬�ֽڽ������Σ�ֻ�Ƚ���Ҫ�õ���λ
		
	// ������ѯ�ȴ�����
	if (HAL_QSPI_AutoPolling(&hqspi, &s_command, &s_config, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // ��ѯ�ȴ�����Ӧ
	}
	return QSPI_W25Qxx_OK; // ͨ����������

}

/*************************************************************************************************
*	�� �� ��: QSPI_W25Qxx_Reset
*	��ڲ���: ��
*	�� �� ֵ: QSPI_W25Qxx_OK - ��λ�ɹ���W25Qxx_ERROR_INIT - ��ʼ������
*	��������: ��λ����
*	˵    ��: ��	
*************************************************************************************************/

int8_t QSPI_W25Qxx_Reset(void)	
{
	QSPI_CommandTypeDef s_command;	// QSPI��������

	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;   	// 1��ָ��ģʽ
	s_command.AddressMode 		 = QSPI_ADDRESS_NONE;   			// �޵�ַģʽ
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; 	// �޽����ֽ� 
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;     	// ��ֹDDRģʽ
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY; 	// DDRģʽ�������ӳ٣������ò���
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;	 	// ÿ�δ������ݶ�����ָ��
	s_command.DataMode 			 = QSPI_DATA_NONE;       			// ������ģʽ	
	s_command.DummyCycles 		 = 0;                     			// �����ڸ���
	s_command.Instruction 		 = W25Qxx_CMD_EnableReset;       // ִ�и�λʹ������

	// ���͸�λʹ������
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) 
	{
		return W25Qxx_ERROR_INIT;			// �������ʧ�ܣ����ش�����Ϣ
	}
	// ʹ���Զ���ѯ��־λ���ȴ�ͨ�Ž���
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING;	// ��ѯ�ȴ�����Ӧ
	}

	s_command.Instruction  = W25Qxx_CMD_ResetDevice;     // ��λ��������    

	//���͸�λ��������
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) 
	{
		return W25Qxx_ERROR_INIT;		  // �������ʧ�ܣ����ش�����Ϣ
	}
	// ʹ���Զ���ѯ��־λ���ȴ�ͨ�Ž���
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING;	// ��ѯ�ȴ�����Ӧ
	}	
	return QSPI_W25Qxx_OK;	// ��λ�ɹ�
}

/*************************************************************************************************
*	�� �� ��: QSPI_W25Qxx_ReadID
*	��ڲ���: ��
*	�� �� ֵ: W25Qxx_ID - ��ȡ��������ID��W25Qxx_ERROR_INIT - ͨ�š���ʼ������
*	��������: ��ʼ�� QSPI ���ã���ȡ����ID
*	˵    ��: ��	
**************************************************************************************************/

uint32_t QSPI_W25Qxx_ReadID(void)	
{
	QSPI_CommandTypeDef s_command;	// QSPI��������
	uint8_t	QSPI_ReceiveBuff[3];		// �洢QSPI����������
	uint32_t	W25Qxx_ID;					// ������ID

	s_command.InstructionMode   = QSPI_INSTRUCTION_1_LINE;    // 1��ָ��ģʽ
	s_command.AddressSize       = QSPI_ADDRESS_32_BITS;     	 // 24λ��ַ
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;  // �޽����ֽ� 
	s_command.DdrMode           = QSPI_DDR_MODE_DISABLE;      // ��ֹDDRģʽ
	s_command.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;  // DDRģʽ�������ӳ٣������ò���
	s_command.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;	 // ÿ�δ������ݶ�����ָ��
	s_command.AddressMode		 = QSPI_ADDRESS_NONE;   		 // �޵�ַģʽ
	s_command.DataMode			 = QSPI_DATA_1_LINE;       	 // 1������ģʽ
	s_command.DummyCycles 		 = 0;                   		 // �����ڸ���
	s_command.NbData 				 = 3;                          // �������ݵĳ���
	s_command.Instruction 		 = W25Qxx_CMD_JedecID;         // ִ�ж�����ID����

	// ����ָ��
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) 
	{
//		return W25Qxx_ERROR_INIT;		// �������ʧ�ܣ����ش�����Ϣ
	}
	// ��������
	if (HAL_QSPI_Receive(&hqspi, QSPI_ReceiveBuff, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) 
	{
//		return W25Qxx_ERROR_TRANSMIT;  // �������ʧ�ܣ����ش�����Ϣ
	}
	// ���õ���������ϳ�ID
	W25Qxx_ID = (QSPI_ReceiveBuff[0] << 16) | (QSPI_ReceiveBuff[1] << 8 ) | QSPI_ReceiveBuff[2];

	return W25Qxx_ID; // ����ID
}



/*************************************************************************************************
*	�� �� ��: QSPI_W25Qxx_MemoryMappedMode
*	��ڲ���: ��
*	�� �� ֵ: QSPI_W25Qxx_OK - дʹ�ܳɹ���W25Qxx_ERROR_WriteEnable - дʹ��ʧ��
*	��������: ��QSPI����Ϊ�ڴ�ӳ��ģʽ
*	˵    ��: ����Ϊ�ڴ�ӳ��ģʽʱ��ֻ�ܶ�������д������	
**************************************************************************************************/

int8_t QSPI_W25Qxx_MemoryMappedMode(void)
{
	QSPI_CommandTypeDef s_command = {0}; // QSPI transmission configuration
	QSPI_MemoryMappedTypeDef s_mem_mapped_cfg ={0}; // Memory mapping access parameters

	QSPI_W25Qxx_Reset(); //Reset W25Qxx

    // Explicitly enter 4-Byte Address Mode to ensure full 64MB access
    s_command.Instruction = W25Qxx_CMD_Enter4ByteAddressMode;
    s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    s_command.AddressMode = QSPI_ADDRESS_NONE;
    if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
        return W25Qxx_ERROR_INIT;

    // Now configure memory-mapped mode with 4-byte addressing
	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressSize = QSPI_ADDRESS_32_BITS; // 24-bit address
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted	
	s_command.AddressMode = QSPI_ADDRESS_4_LINES; // 4-line address mode
	s_command.DataMode = QSPI_DATA_4_LINES; // 4-line data mode
	s_command.DummyCycles = 6; // Number of dummy cycles
	s_command.Instruction = W25Qxx_CMD_FastReadQuad_IO_4B; // In 1-4-4 mode (1 line instruction, 4 lines address, 4 lines data), fast read instructions
	
	s_mem_mapped_cfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE; // Disable timeout counter, nCS remains active
	s_mem_mapped_cfg.TimeOutPeriod = 0; // Timeout judgment period

	
	if (HAL_QSPI_MemoryMapped(&hqspi, &s_command, &s_mem_mapped_cfg) != HAL_OK) // Configure
	{
		return W25Qxx_ERROR_MemoryMapped; // Error setting memory mapping mode
	}

	return QSPI_W25Qxx_OK; // Configuration successful
}

/*************************************************************************************************
*	�� �� ��: QSPI_W25Qxx_WriteEnable
*	��ڲ���: ��
*	�� �� ֵ: QSPI_W25Qxx_OK - дʹ�ܳɹ���W25Qxx_ERROR_WriteEnable - дʹ��ʧ��
*	��������: ����дʹ������
*	˵    ��: ��	
**************************************************************************************************/

int8_t QSPI_W25Qxx_WriteEnable(void)
{
	QSPI_CommandTypeDef s_command; // QSPI transmission configuration
	QSPI_AutoPollingTypeDef s_config; // Polling comparison related configuration parameters

	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressMode = QSPI_ADDRESS_NONE; // No address mode
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted	
	s_command.DataMode = QSPI_DATA_NONE; // No data mode
	s_command.DummyCycles = 0; //Number of dummy cycles
	s_command.Instruction = W25Qxx_CMD_WriteEnable; //Send write enable command

	//Send write enable command
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK) 
	{
		return W25Qxx_ERROR_WriteEnable;	//
	}
	
// Keep querying the W25Qxx_CMD_ReadStatus_REG1 register, and keep comparing W25Qxx_Status_REG1_WEL in the read status byte with 0x02
// Read the first bit of status register 1 (read-only), WEL write enable flag bit. When the flag bit is 1, it means that write operations can be performed.
	
	s_config.Match = 0x02; // Match value
	s_config.Mask = W25Qxx_Status_REG1_WEL; // Read the first bit of status register 1 (read-only), WEL write enable flag bit. When the flag bit is 1, it means that write operations can be performed.
	s_config.MatchMode = QSPI_MATCH_MODE_AND; // AND operation
	s_config.StatusBytesSize = 1; //Number of status bytes
	s_config.Interval = 0x10; // Polling interval
	s_config.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE; // Automatic stop mode

	s_command.Instruction = W25Qxx_CMD_ReadStatus_REG1; // Read status information register
	s_command.DataMode = QSPI_DATA_1_LINE; // 1 line data mode
	s_command.NbData = 1; // Data length

	//Send polling wait command	
	if (HAL_QSPI_AutoPolling(&hqspi, &s_command, &s_config, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // Polling waiting for no response
	}	
	return QSPI_W25Qxx_OK; // Communication ends normally
}

/*************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_SectorErase
*
*	��ڲ���: SectorAddress - Ҫ�����ĵ�ַ
*
*	�� �� ֵ: QSPI_W25Qxx_OK - �����ɹ�
*			    W25Qxx_ERROR_Erase - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: ������������������ÿ�β���4K�ֽ�
*
*	˵    ��: 1.���� W25Q64JV �����ֲ�����Ĳ����ο�ʱ�䣬����ֵΪ 45ms�����ֵΪ400ms
*				 2.ʵ�ʵĲ����ٶȿ��ܴ���45ms��Ҳ����С��45ms
*				 3.flashʹ�õ�ʱ��Խ������������ʱ��Ҳ��Խ��
*
**************************************************************************************************/

int8_t QSPI_W25Qxx_SectorErase(uint32_t SectorAddress)	
{
	QSPI_CommandTypeDef s_command; // QSPI transmission configuration
	
	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressSize = QSPI_ADDRESS_32_BITS; // 32-bit address mode
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted
	s_command.AddressMode = QSPI_ADDRESS_1_LINE; // 1-line address mode
	s_command.DataMode = QSPI_DATA_NONE; // No data
	s_command.DummyCycles = 0; //Number of dummy cycles
	s_command.Address = SectorAddress; // The address to be erased
	s_command.Instruction = W25Qxx_CMD_SectorErase_4B; // Sector erase command

	//Send write enable
	if (QSPI_W25Qxx_WriteEnable() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_WriteEnable; // Write enable failed
	}
	//Issue an erase command
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_Erase; // Erase failed
	}
	//Use the automatic polling flag and wait for the end of erasure
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // Polling waiting for no response
	}
	return QSPI_W25Qxx_OK; // Erase successful
}

/*************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_BlockErase_32K
*
*	��ڲ���: SectorAddress - Ҫ�����ĵ�ַ
*
*	�� �� ֵ: QSPI_W25Qxx_OK - �����ɹ�
*			    W25Qxx_ERROR_Erase - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: ���п����������ÿ�β���32K�ֽ�
*
*	˵    ��: 1.���� W25Q64JV �����ֲ�����Ĳ����ο�ʱ�䣬����ֵΪ 120ms�����ֵΪ1600ms
*				 2.ʵ�ʵĲ����ٶȿ��ܴ���120ms��Ҳ����С��120ms
*				 3.flashʹ�õ�ʱ��Խ������������ʱ��Ҳ��Խ��
*
*************************************************************************************************/

int8_t QSPI_W25Qxx_BlockErase_32K (uint32_t SectorAddress)	
{
	QSPI_CommandTypeDef s_command;	// QSPI��������
	
	s_command.InstructionMode   	= QSPI_INSTRUCTION_1_LINE;    // 1��ָ��ģʽ
	s_command.AddressSize       	= QSPI_ADDRESS_24_BITS;       // 24λ��ַģʽ
	s_command.AlternateByteMode 	= QSPI_ALTERNATE_BYTES_NONE;  //	�޽����ֽ� 
	s_command.DdrMode           	= QSPI_DDR_MODE_DISABLE;      // ��ֹDDRģʽ
	s_command.DdrHoldHalfCycle  	= QSPI_DDR_HHC_ANALOG_DELAY;  // DDRģʽ�������ӳ٣������ò���
	s_command.SIOOMode          	= QSPI_SIOO_INST_EVERY_CMD;	// ÿ�δ������ݶ�����ָ��
	s_command.AddressMode 			= QSPI_ADDRESS_1_LINE;        // 1�ߵ�ַģʽ
	s_command.DataMode 				= QSPI_DATA_NONE;             // ������
	s_command.DummyCycles 			= 0;                          // �����ڸ���
	s_command.Address           	= SectorAddress;              // Ҫ�����ĵ�ַ
	s_command.Instruction	 		= W25Qxx_CMD_BlockErase_32K;  // ��������ÿ�β���32K�ֽ�

	// ����дʹ��	
	if (QSPI_W25Qxx_WriteEnable() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_WriteEnable;		// дʹ��ʧ��
	}
	// ������������
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_Erase;				// ����ʧ��
	}
	// ʹ���Զ���ѯ��־λ���ȴ������Ľ��� 
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING;		// ��ѯ�ȴ�����Ӧ
	}
	return QSPI_W25Qxx_OK;	// �����ɹ�
}

/*************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_BlockErase_64K
*
*	��ڲ���: SectorAddress - Ҫ�����ĵ�ַ
*
*	�� �� ֵ: QSPI_W25Qxx_OK - �����ɹ�
*			    W25Qxx_ERROR_Erase - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: ���п����������ÿ�β���64K�ֽ�
*
*	˵    ��: 1.���� W25Q64JV �����ֲ�����Ĳ����ο�ʱ�䣬����ֵΪ 150ms�����ֵΪ2000ms
*				 2.ʵ�ʵĲ����ٶȿ��ܴ���150ms��Ҳ����С��150ms
*				 3.flashʹ�õ�ʱ��Խ������������ʱ��Ҳ��Խ��
*				 4.ʵ��ʹ�ý���ʹ��64K������������ʱ�����
*
**************************************************************************************************/

int8_t QSPI_W25Qxx_BlockErase_64K (uint32_t SectorAddress)	
{
	QSPI_CommandTypeDef s_command; // QSPI transmission configuration
	
	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressSize = QSPI_ADDRESS_32_BITS; // 32-bit address mode
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted
	s_command.AddressMode = QSPI_ADDRESS_1_LINE; // 1-line address mode
	s_command.DataMode = QSPI_DATA_NONE; // No data
	s_command.DummyCycles = 0; //Number of dummy cycles
	s_command.Address = SectorAddress; // The address to be erased
	s_command.Instruction = W25Qxx_CMD_BlockErase_64K_4B; // Block erase command, each erase 64K bytes

	//Send write enable
	if (QSPI_W25Qxx_WriteEnable() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_WriteEnable; // Write enable failed
	}
	//Issue an erase command
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_Erase; // Erase failed
	}
	//Use the automatic polling flag and wait for the end of erasure
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // Polling waiting for no response
	}
	return QSPI_W25Qxx_OK; // Erase successful
}

/*************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_ChipErase
*
*	��ڲ���: ��
*
*	�� �� ֵ: QSPI_W25Qxx_OK - �����ɹ�
*			    W25Qxx_ERROR_Erase - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: ������Ƭ��������
*
*	˵    ��: 1.���� W25Q64JV �����ֲ�����Ĳ����ο�ʱ�䣬����ֵΪ 20s�����ֵΪ100s
*				 2.ʵ�ʵĲ����ٶȿ��ܴ���20s��Ҳ����С��20s
*				 3.flashʹ�õ�ʱ��Խ������������ʱ��Ҳ��Խ��
*
*************************************************************************************************/

int8_t QSPI_W25Qxx_ChipErase (void)	
{
	QSPI_CommandTypeDef s_command; // QSPI transmission configuration
	QSPI_AutoPollingTypeDef s_config; //Polling waiting for configuration parameters

	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressSize = QSPI_ADDRESS_32_BITS; // 24-bit address mode
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted
	s_command.AddressMode = QSPI_ADDRESS_NONE; // No address
	s_command.DataMode = QSPI_DATA_NONE; // No data
	s_command.DummyCycles = 0; //Number of dummy cycles
	s_command.Instruction = W25Qxx_CMD_ChipErase; // Erase command to erase the entire chip

	//Send write enable	
	if (QSPI_W25Qxx_WriteEnable() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_WriteEnable; // Write enable failed
	}
	//Issue an erase command
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_Erase; // Erase failed
	}

// Keep querying the W25Qxx_CMD_ReadStatus_REG1 register, and keep comparing W25Qxx_Status_REG1_BUSY in the read status byte with 0
//Read bit 0 of status register 1 (read-only), Busy flag, which will be set to 1 when erasing/writing data/writing commands, and is 0 when idle or the communication ends
	
	s_config.Match = 0; // Match value
	s_config.MatchMode = QSPI_MATCH_MODE_AND; // AND operation
	s_config.Interval = 0x10; // Polling interval
	s_config.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE; // Automatic stop mode
	s_config.StatusBytesSize = 1; //Number of status bytes
	s_config.Mask = W25Qxx_Status_REG1_BUSY; // Mask the status byte received in polling mode and only compare the bits needed
	
	s_command.Instruction = W25Qxx_CMD_ReadStatus_REG1; // Read status information register
	s_command.DataMode = QSPI_DATA_1_LINE; // 1 line data mode
	s_command.NbData = 1; // Data length

	//The typical reference time for W25Q64 whole chip erasure is 20s, the maximum time is 100s, the timeout waiting value here W25Qxx_ChipErase_TIMEOUT_MAX is 100S
	if (HAL_QSPI_AutoPolling(&hqspi, &s_command, &s_config, W25Qxx_ChipErase_TIMEOUT_MAX) != HAL_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // Polling waiting for no response
	}
	return QSPI_W25Qxx_OK;
}

/**********************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_WritePage
*
*	��ڲ���: pBuffer 		 - Ҫд�������
*				 WriteAddr 		 - Ҫд�� W25Qxx �ĵ�ַ
*				 NumByteToWrite - ���ݳ��ȣ����ֻ��256�ֽ�
*
*	�� �� ֵ: QSPI_W25Qxx_OK 		     - д���ݳɹ�
*			    W25Qxx_ERROR_WriteEnable - дʹ��ʧ��
*				 W25Qxx_ERROR_TRANSMIT	  - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: ��ҳд�룬���ֻ��256�ֽڣ�������д��֮ǰ���������ɲ�������
*
*	˵    ��: 1.Flash��д��ʱ��Ͳ���ʱ��һ�������޶��ģ�������˵QSPI����ʱ��133M�Ϳ���������ٶȽ���д��
*				 2.���� W25Q64JV �����ֲ������ ҳ(256�ֽ�) д��ο�ʱ�䣬����ֵΪ 0.4ms�����ֵΪ3ms
*				 3.ʵ�ʵ�д���ٶȿ��ܴ���0.4ms��Ҳ����С��0.4ms
*				 4.Flashʹ�õ�ʱ��Խ����д������ʱ��Ҳ��Խ��
*				 5.������д��֮ǰ���������ɲ�������
*
***********************************************************************************************************/

int8_t QSPI_W25Qxx_WritePage(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
{
	QSPI_CommandTypeDef s_command; // QSPI transmission configuration	
	
	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressSize = QSPI_ADDRESS_32_BITS; // 32-bit address
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted	
	s_command.AddressMode = QSPI_ADDRESS_1_LINE; // 1-line address mode
	s_command.DataMode = QSPI_DATA_4_LINES; // 4-line data mode
	s_command.DummyCycles = 0; //Number of dummy cycles
	s_command.NbData = NumByteToWrite; // Data length, up to 256 bytes
	s_command.Address = WriteAddr; //The address to be written to W25Qxx
	s_command.Instruction = W25Qxx_CMD_QuadInputPageProgram_4B; // In 1-1-4 mode (1 line instruction, 1 line address, 4 lines data), page programming instruction
	
	// write enable
	if (QSPI_W25Qxx_WriteEnable() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_WriteEnable; // Write enable failed
	}
	//Write command
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_TRANSMIT; //Transmission data error
	}
	//Start transmitting data
	if (HAL_QSPI_Transmit(&hqspi, pBuffer, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_TRANSMIT; //Transmission data error
	}
	// Use the automatic polling flag to wait for the end of writing
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // Polling waiting for no response
	}
	return QSPI_W25Qxx_OK; // Data written successfully
}

/**********************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_WriteBuffer
*
*	��ڲ���: pBuffer 		 - Ҫд�������
*				 WriteAddr 		 - Ҫд�� W25Qxx �ĵ�ַ
*				 NumByteToWrite - ���ݳ��ȣ�����ܳ���flashоƬ�Ĵ�С
*
*	�� �� ֵ: QSPI_W25Qxx_OK 		     - д���ݳɹ�
*			    W25Qxx_ERROR_WriteEnable - дʹ��ʧ��
*				 W25Qxx_ERROR_TRANSMIT	  - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: д�����ݣ�����ܳ���flashоƬ�Ĵ�С���������ɲ�������
*
*	˵    ��: 1.Flash��д��ʱ��Ͳ���ʱ��һ���������޶��ģ�������˵QSPI����ʱ��133M�Ϳ���������ٶȽ���д��
*				 2.���� W25Q64JV �����ֲ������ ҳ д��ο�ʱ�䣬����ֵΪ 0.4ms�����ֵΪ3ms
*				 3.ʵ�ʵ�д���ٶȿ��ܴ���0.4ms��Ҳ����С��0.4ms
*				 4.Flashʹ�õ�ʱ��Խ����д������ʱ��Ҳ��Խ��
*				 5.������д��֮ǰ���������ɲ�������
*				 6.�ú�����ֲ�� stm32h743i_eval_qspi.c
*
**********************************************************************************************************/

int8_t QSPI_W25Qxx_WriteBuffer(uint8_t* pBuffer, uint32_t WriteAddr, uint32_t Size)
{	
	uint32_t end_addr, current_size, current_addr;
	uint8_t *write_data; //Data to be written

	current_size = W25Qxx_PageSize - (WriteAddr % W25Qxx_PageSize); // Calculate the remaining space of the current page

	if (current_size > Size) // Determine whether the remaining space of the current page is enough to write all data
	{
		current_size = Size; // If enough, get the current length directly
	}

	current_addr = WriteAddr; // Get the address to be written
	end_addr = WriteAddr + Size; // Calculate the end address
	write_data = pBuffer; // Get the data to be written

	do
	{
		//Write data by page
		if(QSPI_W25Qxx_WritePage(write_data, current_addr, current_size) != QSPI_W25Qxx_OK)
		{
			return W25Qxx_ERROR_TRANSMIT;
		}

		else // Successfully write data on a page basis, prepare for the next write of data
		{
			current_addr += current_size; // Calculate the address to be written next
			write_data += current_size; // Get the address of the data storage area to be written next
			// Calculate the length of the next written data
			current_size = ((current_addr + W25Qxx_PageSize) > end_addr) ? (end_addr - current_addr) : W25Qxx_PageSize;
		}
	}
	while (current_addr < end_addr); // Determine whether all data has been written

	return QSPI_W25Qxx_OK; // Data written successfully

}

/**********************************************************************************************************************************
*
*	�� �� ��: QSPI_W25Qxx_ReadBuffer
*
*	��ڲ���: pBuffer 		 - Ҫ��ȡ������
*				 ReadAddr 		 - Ҫ��ȡ W25Qxx �ĵ�ַ
*				 NumByteToRead  - ���ݳ��ȣ�����ܳ���flashоƬ�Ĵ�С
*
*	�� �� ֵ: QSPI_W25Qxx_OK 		     - �����ݳɹ�
*				 W25Qxx_ERROR_TRANSMIT	  - ����ʧ��
*				 W25Qxx_ERROR_AUTOPOLLING - ��ѯ�ȴ�����Ӧ
*
*	��������: ��ȡ���ݣ�����ܳ���flashоƬ�Ĵ�С
*
*	˵    ��: 1.Flash�Ķ�ȡ�ٶ�ȡ����QSPI��ͨ��ʱ�ӣ�����ܳ���133M
*				 2.����ʹ�õ���1-4-4ģʽ��(1��ָ��4�ߵ�ַ4������)�����ٶ�ȡָ�� Fast Read Quad I/O
*				 3.ʹ�ÿ��ٶ�ȡָ�����п����ڵģ�����ο�W25Q64JV���ֲ�  Fast Read Quad I/O  ��0xEB��ָ��
*				 4.ʵ��ʹ���У��Ƿ�ʹ��DMA�����������Ż��ȼ��Լ����ݴ洢����λ��(�ڲ� TCM SRAM ���� AXI SRAM)����Ӱ���ȡ���ٶ�
*			    5.�ڱ������У�ʹ�õ��ǿ⺯������ֱ�Ӷ�д��keil�汾5.30��������AC6.14������ȼ�Oz image size����ȡ�ٶ�Ϊ 7M�ֽ�/S ��
*		         ���ݷ��� TCM SRAM ���� AXI SRAM ���ǲ��Ľ��
*		       6.��ΪCPUֱ�ӷ�������Ĵ�����Ч�ʺܵͣ�ֱ��ʹ��HAL����ж�д�Ļ����ٶȺ�����ʹ��MDMA���ж�ȡ�����Դﵽ 58M�ֽ�/S
*	          7. W25Q64JV ���������������Ƶ��Ϊ133MHz��750��QSPI�������Ƶ��Ҳ��133MHz �����Ƕ���HAL�⺯��ֱ�Ӷ�ȡ���ԣ�
*		          ����ʱ�ӳ���15M�Ѿ���������������������ٶ�Ҫ��ߵĳ��Ͽ�����MDMA�ķ�ʽ
*
*****************************************************************************************************************FANKE************/

int8_t QSPI_W25Qxx_ReadBuffer(uint8_t* pBuffer, uint32_t ReadAddr, uint32_t NumByteToRead)
{
	QSPI_CommandTypeDef s_command; // QSPI transmission configuration
	
	s_command.InstructionMode = QSPI_INSTRUCTION_1_LINE; // 1-line instruction mode
	s_command.AddressSize = QSPI_ADDRESS_32_BITS; // 32-bit address
	s_command.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE; // No alternate bytes
	s_command.DdrMode = QSPI_DDR_MODE_DISABLE; // Disable DDR mode
	s_command.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY; // Data delay in DDR mode, not used here
	s_command.SIOOMode = QSPI_SIOO_INST_EVERY_CMD; // Send instructions every time data is transmitted	
	s_command.AddressMode = QSPI_ADDRESS_4_LINES; // 4-line address mode
	s_command.DataMode = QSPI_DATA_4_LINES; // 4-line data mode
	s_command.DummyCycles = 6; // Number of dummy cycles
	s_command.NbData = NumByteToRead; // Data length, the maximum size cannot exceed the size of the flash chip
	s_command.Address = ReadAddr; // The address of W25Qxx to be read
	s_command.Instruction = W25Qxx_CMD_FastReadQuad_IO_4B; // In 1-4-4 mode (1 line instruction, 4 lines address, 4 lines data), fast read instructions
	
	//Send read command
	if (HAL_QSPI_Command(&hqspi, &s_command, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_TRANSMIT; //Transmission data error
	}

	// Receive data
	
	if (HAL_QSPI_Receive(&hqspi, pBuffer, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	{
		return W25Qxx_ERROR_TRANSMIT; //Transmission data error
	}

	//Use the automatic polling flag and wait for the end of reception
	
	if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK)
	{
		return W25Qxx_ERROR_AUTOPOLLING; // Polling waiting for no response
	}
	
	return QSPI_W25Qxx_OK; //Read data successfully
}

int8_t QSPI_W25Qxx_QuadEnable(void) {
    QSPI_CommandTypeDef cmd = {0};
    uint8_t status2;

    // Read Status Register 2
    cmd.Instruction = W25Qxx_CMD_ReadStatus_REG2;
    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = 1;
    if (HAL_QSPI_Command(&hqspi, &cmd, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return W25Qxx_ERROR_INIT;
    if (HAL_QSPI_Receive(&hqspi, &status2, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return W25Qxx_ERROR_INIT;

    // If already enabled, return OK
    if (status2 & W25Qxx_Status_REG2_QE)
    	return QSPI_W25Qxx_OK;

    // Write Enable
    if (QSPI_W25Qxx_WriteEnable() != QSPI_W25Qxx_OK)
    	return W25Qxx_ERROR_WriteEnable;

    // Set QE bit and write back
    status2 |= W25Qxx_Status_REG2_QE;
    cmd.Instruction = W25Qxx_CMD_WriteStatus_REG2;
    if (HAL_QSPI_Command(&hqspi, &cmd, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return W25Qxx_ERROR_INIT;
    if (HAL_QSPI_Transmit(&hqspi, &status2, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return W25Qxx_ERROR_TRANSMIT;

    // Wait for write to complete
    if (QSPI_W25Qxx_AutoPollingMemReady() != QSPI_W25Qxx_OK) return W25Qxx_ERROR_AUTOPOLLING;

    return QSPI_W25Qxx_OK;
}



int8_t QSPI_W25Qxx_SetADP(void) {
    uint8_t status3;
    QSPI_CommandTypeDef cmd = {0};

    // Read Status Register 3
    cmd.Instruction = W25Qxx_CMD_ReadStatus_REG3;
    cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = 1;
    if (HAL_QSPI_Command(&hqspi, &cmd, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return -1;
    if (HAL_QSPI_Receive(&hqspi, &status3, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return -1;

    if (status3 & W25Qxx_Status_REG3_ADP)
    	return 0; // Already set

    // Write Enable
    if (QSPI_W25Qxx_WriteEnable() != 0)
    	return -1;

    // Write Status Register 3 with ADP=1
    status3 |= W25Qxx_Status_REG3_ADP;
    cmd.Instruction = W25Qxx_CMD_WriteStatus_REG3;
    cmd.DataMode = QSPI_DATA_1_LINE;
    cmd.NbData = 1;
    if (HAL_QSPI_Command(&hqspi, &cmd, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return -1;
    if (HAL_QSPI_Transmit(&hqspi, &status3, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    	return -1;

    // Wait for write to complete
    return QSPI_W25Qxx_AutoPollingMemReady();
}

//	ʵ��ƽ̨������STM32H750XBH6���İ� ���ͺţ�FK750M4-XBH6��

/********************************************************************************************************************************************************************************************************FANKE**********/

