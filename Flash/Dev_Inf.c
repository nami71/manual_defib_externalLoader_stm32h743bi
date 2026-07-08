/***********************************************************************/
/*  This file is part of the ARM Toolchain package                     */
/*  Copyright (c) 2020 Keil - An ARM Company. All rights reserved.     */
/***********************************************************************/
/*                                                                     */
/*  FlashDev.c:  Device Description for STM32H7 + W25Q512 (64MB) QSPI   */
/*                                                                     */
/***********************************************************************/

#include "Dev_Inf.H"       

#if defined (__ICCARM__)
__root struct StorageInfo const StorageInfo  =  {
#else
struct StorageInfo const StorageInfo =  {
#endif
	
    "AED_EXTERNAL_LOADER_V1",         // Device Name
    NOR_FLASH,                       // Device Type (3 = NOR_FLASH)
    0x90000000,                      // Device Start Address (QSPI memory-mapped base)
    64 * 1024 * 1024,                // Device Size: 64 MB
    256,                             // Programming Page Size (256 bytes)
    0xFF,                            // Erased memory content
    {                                // Sector layout
        { 1024, 64 * 1024 },         // 1024 sectors of 64KB each (total 64MB)
        { 0, 0 }                     // Terminator (required)
    }
};