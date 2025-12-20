/*
 * hafiza.h
 *
 * Created on: Dec 19, 2025
 * Author: Gemini
 */

#ifndef INC_HAFIZA_H_
#define INC_HAFIZA_H_

#include "stm32f4xx_hal.h"

// Toplam 6 adet PID grubu (Roll In, Roll Out, Pitch In, Pitch Out, Yaw Heading, Yaw Rate)
#define PID_GROUP_COUNT 6

// Flash hafızanın son sektörü (STM32F446RE 512KB için Sector 7: 0x08060000)
// Eğer 256KB versiyon kullanıyorsanız bu adresi Sector 5 (0x08020000) olarak değiştirin.
#define FLASH_USER_START_ADDR   0x08060000

// Veri yapısı
typedef struct {
    float kp;
    float ki;
    float kd;
    float ke;
} PID_Gain_t;

typedef struct {
    PID_Gain_t pid_groups[PID_GROUP_COUNT];
    uint32_t magic_number; // Hafızanın daha önce yazılıp yazılmadığını kontrol etmek için
} App_Settings_t;


void EP_Init(void);
void EP_PIDGain_Read(uint8_t id, float *p, float *i, float *d, float *e);
void EP_PIDGain_Write(uint8_t id, float p, float i, float d, float e);
void EP_Save_All(void); // RAM'deki veriyi Flash'a yazar

#endif /* INC_HAFIZA_H_ */
