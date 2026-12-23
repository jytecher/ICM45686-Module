// Jytecher（原JYTech）ICM45686 Arduino I2C 纯串口输出示例
// 官网: www.jytecher.com | QQ技术交流群: 1047015163

#include <Wire.h>

// =========================================================================
// I2C 7位从机地址宏配置（由模块 Pin1/AD0 引脚电平决定）
// 硬件版本差异注意：
//   - ICM45686 v1.0 模块：Pin1(AD0/SDO) 板载上拉，悬空默认为 0x69，接 GND 为 0x68
//   - ICM45686 v1.2 模块：Pin1(AD0/SDO) 无板载上下拉，I2C 模式下禁止悬空，
//                         必须外接 VCC(3.3V) 选 0x69 或外接 GND 选 0x68！
// I2C 模式下 AP_CS(CS) 需保持高电平（模块默认上拉）。
// =========================================================================
#define ICM_I2C_ADDR_LOW   0x68  // Pin1(AD0) 接 GND
#define ICM_I2C_ADDR_HIGH  0x69  // Pin1(AD0) 接 VCC(3.3V)（v1.0 模块悬空默认）
#ifndef ICM_I2C_ADDR
#define ICM_I2C_ADDR       ICM_I2C_ADDR_HIGH  // 按实际接线二选一
#endif

#define WHO_AM_I_REG       0x72
#define EXPECTED_WHO_AM_I  0xE9

// Bank 0 直接寄存器地址（上电默认 Little Endian）
#define ACCEL_DATA_X1_UI   0x00
#define GYRO_DATA_X1_UI    0x06
#define TEMP_DATA1_UI      0x0C

#define PWR_MGMT0          0x10  // 加速度计/陀螺仪电源模式
#define ACCEL_CONFIG0      0x1B  // 加速度计量程与 ODR
#define GYRO_CONFIG0       0x1C  // 陀螺仪量程与 ODR

// 间接寄存器访问口（0x7C = IREG_ADDR_15_8 高字节，0x7D = IREG_ADDR_7_0 低字节）
#define IREG_ADDR_15_8     0x7C
#define IPREG_SYS2_REG_131 0xA583  // 加速度计 UI 低通滤波带宽
#define IPREG_SYS1_REG_172 0xA4AC  // 陀螺仪 UI 低通滤波带宽

#define ACC_SENSITIVITY_MG (4.0f / 32.768f)      // ±4g -> mg/LSB
#define GYRO_SENSITIVITY   (1000.0f / 32768.0f)  // ±1000 dps -> dps/LSB

int16_t ax, ay, az, gx, gy, gz, temp_raw;

void writeReg(uint8_t address, uint8_t subAddress, uint8_t data) {
  Wire.beginTransmission(address);
  Wire.write(subAddress);
  Wire.write(data);
  Wire.endTransmission();
}

void writeIreg(uint8_t address, uint16_t iregAddr, uint8_t data) {
  Wire.beginTransmission(address);
  Wire.write(IREG_ADDR_15_8);
  Wire.write((uint8_t)((iregAddr >> 8) & 0xFF));
  Wire.write((uint8_t)(iregAddr & 0xFF));
  Wire.write(data);
  Wire.endTransmission();
  delayMicroseconds(10);
}

uint8_t readReg(uint8_t address, uint8_t subAddress) {
  uint8_t data = 0;
  Wire.beginTransmission(address);
  Wire.write(subAddress);
  if (Wire.endTransmission(false) != 0) {
    return 0;
  }
  if (Wire.requestFrom(address, (uint8_t)1) == 1) {
    data = Wire.read();
  }
  return data;
}

void readRegs(uint8_t address, uint8_t subAddress, uint8_t count, uint8_t data[]) {
  uint8_t i = 0;
  Wire.beginTransmission(address);
  Wire.write(subAddress);
  if (Wire.endTransmission(false) != 0) {
    return;
  }
  Wire.requestFrom(address, count);
  while (Wire.available() && i < count) {
    data[i++] = Wire.read();
  }
}

void ICM45686_getacc(int16_t* x, int16_t* y, int16_t* z) {
  uint8_t buffer[6] = {0};
  readRegs(ICM_I2C_ADDR, ACCEL_DATA_X1_UI, 6, buffer);
  *x = (int16_t)((buffer[1] << 8) | buffer[0]);
  *y = (int16_t)((buffer[3] << 8) | buffer[2]);
  *z = (int16_t)((buffer[5] << 8) | buffer[4]);
}

void ICM45686_getgyro(int16_t* x, int16_t* y, int16_t* z) {
  uint8_t buffer[6] = {0};
  readRegs(ICM_I2C_ADDR, GYRO_DATA_X1_UI, 6, buffer);
  *x = (int16_t)((buffer[1] << 8) | buffer[0]);
  *y = (int16_t)((buffer[3] << 8) | buffer[2]);
  *z = (int16_t)((buffer[5] << 8) | buffer[4]);
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);
  delay(100);

  Serial.println("=========================================");
  Serial.println("  Jytecher (formerly JYTech) ICM45686 Demo");
  Serial.println("  Web: www.jytecher.com  QQ: 1047015163");
  Serial.println("=========================================");

  // I2C 上电首次通信可能 NACK（AN-000364），读取失败时重试一次
  uint8_t whoAmI = readReg(ICM_I2C_ADDR, WHO_AM_I_REG);
  if (whoAmI != EXPECTED_WHO_AM_I) {
    whoAmI = readReg(ICM_I2C_ADDR, WHO_AM_I_REG);
  }
  if (whoAmI == EXPECTED_WHO_AM_I) {
    Serial.println("ICM45686 init OK (WHO_AM_I = 0xE9)");
  } else {
    Serial.print("ICM45686 init failed! WHO_AM_I = 0x");
    Serial.println(whoAmI, HEX);
    while (1) {
      delay(1000);
    }
  }

  writeReg(ICM_I2C_ADDR, ACCEL_CONFIG0, 0x38);            // 加速度计 ±4g, 200 Hz ODR
  writeIreg(ICM_I2C_ADDR, IPREG_SYS2_REG_131, 0x01);      // 加速度计 UI LPF = ODR / 4

  writeReg(ICM_I2C_ADDR, GYRO_CONFIG0, 0x28);             // 陀螺仪 ±1000 dps, 200 Hz ODR
  writeIreg(ICM_I2C_ADDR, IPREG_SYS1_REG_172, 0x01);      // 陀螺仪 UI LPF = ODR / 4

  writeReg(ICM_I2C_ADDR, PWR_MGMT0, 0x0F);                // 陀螺仪和加速度计均进入 Low Noise 模式
  delay(50);
}

void loop() {
  ICM45686_getacc(&ax, &ay, &az);
  ICM45686_getgyro(&gx, &gy, &gz);

  uint8_t temp_buffer[2] = {0};
  readRegs(ICM_I2C_ADDR, TEMP_DATA1_UI, 2, temp_buffer);
  temp_raw = (int16_t)((temp_buffer[1] << 8) | temp_buffer[0]);
  float temp_c = 25.0f + (float)temp_raw / 128.0f;

  Serial.print("acc(mg):");
  Serial.print(ax * ACC_SENSITIVITY_MG, 2);
  Serial.print("\t");
  Serial.print(ay * ACC_SENSITIVITY_MG, 2);
  Serial.print("\t");
  Serial.print(az * ACC_SENSITIVITY_MG, 2);
  Serial.print("\tgyro(dps):");
  Serial.print(gx * GYRO_SENSITIVITY, 2);
  Serial.print("\t");
  Serial.print(gy * GYRO_SENSITIVITY, 2);
  Serial.print("\t");
  Serial.print(gz * GYRO_SENSITIVITY, 2);
  Serial.print("\ttemp(C):");
  Serial.println(temp_c, 2);

  delay(20);  // 约 50 Hz
}
