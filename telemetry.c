/*
 * telemetry.c
 *	Last touch: Dec 21, 2025
 *  Created on: Aug 7, 2025
 *  	Author: kadir
 */

#include "stm32f4xx_hal.h"
#include "telemetry.h"
#include "veriler.h"
#include <string.h>

UART_HandleTypeDef *telemetry_huart;
uint8_t telemetry_tx_buf[60];
uint8_t telemetry_rx_buf[20];
uint8_t telemetry_rx_cplt_flag;

void Telemetry_Init(UART_HandleTypeDef *huart)
{
    telemetry_huart = huart;
}

void Encode_Packet1(unsigned char* telemetry_tx_buf)
{
	telemetry_tx_buf[0] = 0x46;
    telemetry_tx_buf[1] = 0x43;

    telemetry_tx_buf[2] = 0x10;

    telemetry_tx_buf[3] = (short)(MSG_Roll*100);
    telemetry_tx_buf[4] = ((short)(MSG_Roll*100)) >> 8;

    telemetry_tx_buf[5] = (short)(MSG_Pitch*100);
    telemetry_tx_buf[6] = ((short)(MSG_Pitch*100)) >> 8;

    telemetry_tx_buf[7] = (unsigned short)(MSG_Yaw*100);
    telemetry_tx_buf[8] = ((unsigned short)(MSG_Yaw*100)) >> 8;

    telemetry_tx_buf[9]  = (short)(MSG_Altitude*10);
    telemetry_tx_buf[10] = ((short)(MSG_Altitude*10)) >> 8;

    telemetry_tx_buf[11] = (short)(MSG_PW_Channel_1_Right_Horizontal);
    telemetry_tx_buf[12] = (short)(MSG_PW_Channel_1_Right_Horizontal) >> 8;

    telemetry_tx_buf[13] = (short)(MSG_PW_Channel_2_Right_Vertical);
    telemetry_tx_buf[14] = (short)(MSG_PW_Channel_2_Right_Vertical) >> 8;

    telemetry_tx_buf[15] = (short)(MSG_PW_Channel_3_Left_Horizontal);
    telemetry_tx_buf[16] = (short)(MSG_PW_Channel_3_Left_Horizontal) >> 8;

    telemetry_tx_buf[17] = (short)(MSG_PW_Channel_4_Left_Vertical);
    telemetry_tx_buf[18] = (short)(MSG_PW_Channel_4_Left_Vertical) >> 8;

    telemetry_tx_buf[19] = 0xff;

    for(int i = 0; i < 19; i++) telemetry_tx_buf[19] -= telemetry_tx_buf[i];
}

void Encode_Packet2(unsigned char* telemetry_tx_buf)
{
    telemetry_tx_buf[0] = 0x46;
    telemetry_tx_buf[1] = 0x43;

    telemetry_tx_buf[2] = 0x11;

    telemetry_tx_buf[3] = (int32_t)(MSG_Latitude);
    telemetry_tx_buf[4] = (int32_t)(MSG_Latitude) >> 8;
    telemetry_tx_buf[5] = (int32_t)(MSG_Latitude) >> 16;
    telemetry_tx_buf[6] = (int32_t)(MSG_Latitude) >> 24;

    telemetry_tx_buf[7] = (int32_t)(MSG_Longitude);
    telemetry_tx_buf[8] = (int32_t)(MSG_Longitude) >> 8;
    telemetry_tx_buf[9] = (int32_t)(MSG_Longitude) >> 16;
    telemetry_tx_buf[10] = (int32_t)(MSG_Longitude) >> 24;

    telemetry_tx_buf[11] = (uint8_t)(MSG_Connected_Satellites);

    telemetry_tx_buf[12] = (uint8_t)(MSG_Battery_Percentage);

    telemetry_tx_buf[13] = (uint8_t)(MSG_PW_Channel_5);

    telemetry_tx_buf[14] = (uint8_t)(MSG_PW_Channel_6);

    telemetry_tx_buf[15] = (int16_t)(MSG_Horizontal_Speed);
    telemetry_tx_buf[16] = (int16_t)(MSG_Horizontal_Speed) >> 8;

    telemetry_tx_buf[17] = (int16_t)(MSG_Vertical_Speed);
    telemetry_tx_buf[18] = (int16_t)(MSG_Vertical_Speed) >> 8;

    telemetry_tx_buf[19] = 0xff;

    for(int i = 0; i < 19; i++) telemetry_tx_buf[19] -= telemetry_tx_buf[i];
}

void Encode_Packet3(unsigned char* telemetry_tx_buf)
{
	telemetry_tx_buf[0] = 0x46;
    telemetry_tx_buf[1] = 0x43;

    telemetry_tx_buf[2] = 0x12;

    telemetry_tx_buf[3] = (int16_t)(MSG_Model_ID);
    telemetry_tx_buf[4] = (int16_t)(MSG_Model_ID) >> 8;

    telemetry_tx_buf[5] = (int16_t)(MSG_FREE_1);
    telemetry_tx_buf[6] = (int16_t)(MSG_FREE_1) >> 8;

    telemetry_tx_buf[7] = (uint8_t)(MSG_PW_Channel_7);

    telemetry_tx_buf[8] = (uint8_t)(MSG_PW_Channel_8);

    telemetry_tx_buf[9]  = 0x00;
    telemetry_tx_buf[10] = 0x00;
    telemetry_tx_buf[11] = 0x00;
    telemetry_tx_buf[12] = 0x00;
    telemetry_tx_buf[13] = 0x00;
    telemetry_tx_buf[14] = 0x00;
    telemetry_tx_buf[15] = 0x00;
    telemetry_tx_buf[16] = 0x00;
    telemetry_tx_buf[17] = 0x00;
    telemetry_tx_buf[18] = 0x00;

    telemetry_tx_buf[19] = 0xff;

    for(int i = 0; i < 19; i++) telemetry_tx_buf[19] -= telemetry_tx_buf[i];
}

// PID Begin

float p_1_1, p_1_2, p_1_3, p_1_4; // pid_Kp_roll_rate,   pid_Ki_roll_rate,   pid_Kd_roll_rate,   pid_p_gain_roll_angle
float p_2_1, p_2_2, p_2_3, p_2_4; // pid_Kp_pitch_rate,  pid_Ki_pitch_rate,  pid_Kd_pitch_rate,  pid_p_gain_pitch_angle
float p_3_1, p_3_2, p_3_3, p_3_4; // pid_Kp_yaw_rate,    pid_Ki_yaw_rate,    pid_Kd_yaw_rate,    pid_p_gain_yaw_angle
float p_4_1, p_4_2, p_4_3, p_4_4; // pid_Kp_height_rate, pid_Ki_height_rate, pid_Kd_height_rate, pid_Kp_height
float p_5_1, p_5_2, p_5_3, p_5_4; // pid_Kp_north_rate,  pid_Ki_north_rate,  pid_Kd_north_rate,  pid_Kp_north
float p_6_1, p_6_2, p_6_3, p_6_4; // pid_Kp_east_rate,   pid_Ki_east_rate,   pid_Kd_east_rate,   pid_Kp_east

void Encode_Msg_PID_Gain(unsigned char* telemetry_tx_buf, unsigned char id, float p, float i, float d, float e)
{
	telemetry_tx_buf[0] = 0x46;
	telemetry_tx_buf[1] = 0x43;
	telemetry_tx_buf[2] = id;

	*(float*)&telemetry_tx_buf[3] = p;
	*(float*)&telemetry_tx_buf[7] = i;
	*(float*)&telemetry_tx_buf[11] = d;
	*(float*)&telemetry_tx_buf[15] = e;

	telemetry_tx_buf[19] = 0xff;

	for(int i = 0; i < 19; i++) telemetry_tx_buf[19] -= telemetry_tx_buf[i];
}

// PID End
