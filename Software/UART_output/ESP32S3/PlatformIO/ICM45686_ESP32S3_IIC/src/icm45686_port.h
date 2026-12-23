#ifndef ICM45686_PORT_H
#define ICM45686_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * ICM45686 驱动与 ESP32-S3 (PlatformIO / Arduino) I2C 底层适配层。
 * 默认接线：
 *   SDA -> GPIO8
 *   SCL -> GPIO9
 *   Pin1(AD0)：v1.0 板载上拉(悬空0x69)；v1.2 无上下拉须外接 VCC(0x69)/GND(0x68)，通过 ICM_I2C_ADDR 宏配置
 */

int setup_imu(int use_ln, int accel_en, int gyro_en);
int bsp_IcmGetRawData(float accel_mg[3], float gyro_dps[3], float *temp_degc);

#ifdef __cplusplus
}
#endif

#endif
