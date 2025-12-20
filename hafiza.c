/*
 * hafiza.c
 *
 * Created on: Dec 19, 2025
 * Author: Gemini
 */

#include "hafiza.h"
#include <string.h> // memcpy icin

// RAM'de tutulacak ayarların kopyası
App_Settings_t current_settings;

// İlk çalışmada (Flash boşsa) yüklenecek varsayılan değerler
const PID_Gain_t defaults[PID_GROUP_COUNT] = {
    {0.593f, 3.9f, 0.022f, 0.0f},  // 0: Roll Rate (In)
    {6.42f,  0.0f, 0.0f,   0.0f},  // 1: Roll Angle (Out)
    {0.731f, 3.9f, 0.028f, 0.0f},  // 2: Pitch Rate (In)
    {6.42f,  0.0f, 0.0f,   0.0f},  // 3: Pitch Angle (Out)
    {1.0f,   0.0f, 0.0f,   0.0f},  // 4: Yaw Heading
    {2.0f,   0.3f, 0.004f, 0.0f}   // 5: Yaw Rate
};

// Flash Sektörünü Silme ve Yazma Fonksiyonu
// STM32F446RE Sector 7 (128KB) kullanılır.
static uint32_t GetSector(uint32_t Address)
{
    uint32_t sector = 0;
    if((Address < 0x08004000) && (Address >= 0x08000000)) sector = FLASH_SECTOR_0;
    else if((Address < 0x08008000) && (Address >= 0x08004000)) sector = FLASH_SECTOR_1;
    else if((Address < 0x0800C000) && (Address >= 0x08008000)) sector = FLASH_SECTOR_2;
    else if((Address < 0x08010000) && (Address >= 0x0800C000)) sector = FLASH_SECTOR_3;
    else if((Address < 0x08020000) && (Address >= 0x08010000)) sector = FLASH_SECTOR_4;
    else if((Address < 0x08040000) && (Address >= 0x08020000)) sector = FLASH_SECTOR_5;
    else if((Address < 0x08060000) && (Address >= 0x08040000)) sector = FLASH_SECTOR_6;
    else if((Address < 0x08080000) && (Address >= 0x08060000)) sector = FLASH_SECTOR_7;
    return sector;
}

// Tüm ayarları Flash'a yazar
void EP_Save_All(void)
{
	//if (is_armed == 1) // Arm edilmişse çık , ayrıca değişkeni extern yapmayı veya güncellemeyi unutma
	//{
	//	return;
	//}

    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;
    uint32_t Address = FLASH_USER_START_ADDR;
    uint32_t *pData = (uint32_t*)&current_settings;
    int i;

    HAL_FLASH_Unlock();

    // Sektörü Sil (Sector 7)
    EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
    EraseInitStruct.Sector = GetSector(FLASH_USER_START_ADDR);
    EraseInitStruct.NbSectors = 1;

    if (HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError) != HAL_OK)
    {
        HAL_FLASH_Lock();
        return; // Hata
    }

    // Veriyi Yaz (Word Word)
    // sizeof(App_Settings_t) bayt kadar yazar
    for (i = 0; i < sizeof(App_Settings_t); i += 4)
    {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, Address, *pData) == HAL_OK)
        {
            Address += 4;
            pData++;
        }
        else
        {
            break; // Yazma hatası
        }
    }

    HAL_FLASH_Lock();
}

void EP_Init(void)
{
    App_Settings_t *flash_data = (App_Settings_t*)FLASH_USER_START_ADDR;

    // Magic number kontrolü (0xDEADBEEF rastgele seçilmiş bir imza değeridir)
    if (flash_data->magic_number == 0xDEADBEEF)
    {
        // Flash dolu, veriyi RAM'e çek
        memcpy(&current_settings, flash_data, sizeof(App_Settings_t));
    }
    else
    {
        // Flash boş veya bozuk, varsayılanları yükle
        for(int i=0; i<PID_GROUP_COUNT; i++)
        {
            current_settings.pid_groups[i] = defaults[i];
        }
        current_settings.magic_number = 0xDEADBEEF;

        // Varsayılanları Flash'a kaydet
        EP_Save_All();
    }
}

void EP_PIDGain_Read(uint8_t id, float *p, float *i, float *d, float *e)
{
    if (id >= PID_GROUP_COUNT) return;

    *p = current_settings.pid_groups[id].kp;
    *i = current_settings.pid_groups[id].ki;
    *d = current_settings.pid_groups[id].kd;
    *e = current_settings.pid_groups[id].ke;
}

void EP_PIDGain_Write(uint8_t id, float p, float i, float d, float e)
{
    if (id >= PID_GROUP_COUNT) return;

    // Önce RAM'deki veriyi güncelle
    current_settings.pid_groups[id].kp = p;
    current_settings.pid_groups[id].ki = i;
    current_settings.pid_groups[id].kd = d;
    current_settings.pid_groups[id].ke = e;

    // Sonra RAM'deki tüm yapıyı Flash'a yaz
    // UYARI: Bu işlem işlemciyi yaklaşık 1-2 saniye dondurabilir (Sector Erase yüzünden).
    EP_Save_All();
}
