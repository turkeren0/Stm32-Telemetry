/*
 * telemetry.h
 *
 *  Created on: Aug 7, 2025
 *      Author: kadir
 */

#ifndef TELEMETRY_H
#define TELEMETRY_H

#include "main.h"

extern uint8_t uart2_rx_data;
extern uint8_t tim7_20ms_flag;
extern uint8_t tim7_100ms_flag;
extern uint8_t telemetry_tx_buf[60];

void Telemetry_Init(UART_HandleTypeDef *huart);
void Encode_Packet1(unsigned char* telemetry_tx_buf);
void Encode_Packet2(unsigned char* telemetry_tx_buf);
void Encode_Packet3(unsigned char* telemetry_tx_buf);

// PID Begin

extern uint8_t telemetry_rx_buf[20];
extern uint8_t telemetry_rx_cplt_flag;

/* Group 1: Roll In */
extern float p_1_1; // roll_in_kp
extern float p_1_2; // roll_in_ki
extern float p_1_3; // roll_in_kd
extern float p_1_4; // roll_in_ke

/* Group 2: Roll Out */
extern float p_2_1; // roll_out_kp
extern float p_2_2; // roll_out_ki
extern float p_2_3; // roll_out_kd
extern float p_2_4; // roll_out_ke

/* Group 3: Pitch In */
extern float p_3_1; // pitch_in_kp
extern float p_3_2; // pitch_in_ki
extern float p_3_3; // pitch_in_kd
extern float p_3_4; // pitch_in_ke

/* Group 4: Pitch Out */
extern float p_4_1; // pitch_out_kp
extern float p_4_2; // pitch_out_ki
extern float p_4_3; // pitch_out_kd
extern float p_4_4; // pitch_out_ke

/* Group 5: Yaw Heading */
extern float p_5_1; // yaw_heading_kp
extern float p_5_2; // yaw_heading_ki
extern float p_5_3; // yaw_heading_kd
extern float p_5_4; // yaw_heading_ke

/* Group 6: Yaw Rate */
extern float p_6_1; // yaw_rate_kp
extern float p_6_2; // yaw_rate_ki
extern float p_6_3; // yaw_rate_kd
extern float p_6_4; // yaw_rate_ke

void Encode_Msg_PID_Gain(unsigned char* telemetry_tx_buf, unsigned char id, float p, float i, float d, float e);

/*
extern float roll_in_kp;
extern float roll_in_ki;
extern float roll_in_kd;
extern float roll_in_ke;

extern float roll_out_kp;
extern float roll_out_ki;
extern float roll_out_kd;
extern float roll_out_ke;

extern float pitch_in_kp;
extern float pitch_in_ki;
extern float pitch_in_kd;
extern float pitch_in_ke;

extern float pitch_out_kp;
extern float pitch_out_ki;
extern float pitch_out_kd;
extern float pitch_out_ke;

extern float yaw_heading_kp;
extern float yaw_heading_ki;
extern float yaw_heading_kd;
extern float yaw_heading_ke;

extern float yaw_rate_kp;
extern float yaw_rate_ki;
extern float yaw_rate_kd;
extern float yaw_rate_ke;
*/

#endif // TELEMETRY_H
