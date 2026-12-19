#pragma once

#include <MPU6050.h>
#include <cstdint>

inline static constexpr uint8_t mpuCount = 1;

inline MPU6050 mpu[mpuCount] = {
    (0x68),
    // (0x69),
};

struct MotionData {
    int16_t accelX, accelY, accelZ;
    int16_t gyroX, gyroY, gyroZ;
};
inline MotionData sample[mpuCount];

class HelperUtil {
  public:
    void initMPU(MPU6050& sensor);
    bool checkMPU(MPU6050& sensor, const char* label);
    void setOffsets(MPU6050& sensor, int16_t accelX, int16_t accelY, int16_t accelZ, int16_t gyroX,
                    int16_t gyroY, int16_t gyroZ);
    void printOffsets(MPU6050& sensor, const char* label);
};
extern HelperUtil helper;
