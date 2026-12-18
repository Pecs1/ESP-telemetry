#include "helper.h"

#include "atria/utils/logger.h"

#define MODULE_NAME "helper"

void HelperUtil::initMPU(MPU6050& sensor) {
    sensor.initialize();

    logger.debug(MODULE_NAME, "device ID: 0x%X", sensor.getDeviceID());
    logger.debug(MODULE_NAME, "is sleep enabled? %s", sensor.getSleepEnabled() ? "YES" : "NO");
}

bool HelperUtil::checkMPU(MPU6050& sensor, const char* label) {
    if (!sensor.testConnection()) {
        logger.err(MODULE_NAME, "%s failed to connect", label);
        return false;
    } else {
        logger.info(MODULE_NAME, "%s connected successfully", label);
        return true;
    }
}

void HelperUtil::printOffsets(MPU6050& sensor, const char* label) {
    logger.info(MODULE_NAME, "%s sensor accel offsets x: %i | y: %i | z: %i", label,
                sensor.getXAccelOffset(), sensor.getYAccelOffset(), sensor.getZAccelOffset());
    logger.info(MODULE_NAME, "%s sensor gyro offsets x: %i | y: %i | z: %i", label,
                sensor.getXGyroOffset(), sensor.getYGyroOffset(), sensor.getZGyroOffset());
}

void HelperUtil::setOffsets(MPU6050& sensor, int16_t accelX, int16_t accelY, int16_t accelZ,
                            int16_t gyroX, int16_t gyroY, int16_t gyroZ) {
    sensor.setXAccelOffset(accelX);
    sensor.setYAccelOffset(accelY);
    sensor.setZAccelOffset(accelZ);
    sensor.setXGyroOffset(gyroX);
    sensor.setYGyroOffset(gyroY);
    sensor.setZGyroOffset(gyroZ);
}

HelperUtil helper;
