/*
 * veriler.h
 *
 *  Created on: Aug 7, 2025
 *      Author: kadir
 */

#ifndef INC_VERILER_H_
#define INC_VERILER_H_

extern float MSG_Roll;
extern float MSG_Pitch;
extern float MSG_Yaw;
extern float MSG_Altitude;

extern int16_t MSG_PW_Channel_1_Right_Horizontal;
extern int16_t MSG_PW_Channel_2_Right_Vertical;
extern int16_t MSG_PW_Channel_3_Left_Horizontal;
extern int16_t MSG_PW_Channel_4_Left_Vertical;

extern int32_t MSG_Latitude;
extern int32_t MSG_Longitude;

extern uint8_t MSG_Connected_Satellites;
extern uint8_t MSG_Battery_Percentage;
extern uint8_t MSG_PW_Channel_5;
extern uint8_t MSG_PW_Channel_6;

extern int16_t MSG_Horizontal_Speed;
extern int16_t MSG_Vertical_Speed;

extern int16_t MSG_Model_ID;
extern int16_t MSG_FREE_1;

extern uint8_t MSG_PW_Channel_7;
extern uint8_t MSG_PW_Channel_8;

#endif /* INC_VERILER_H_ */
