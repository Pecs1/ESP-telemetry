#define WIRELESS_USE_ESPNOW

#include "atria/core.h"
#include "atria/wireless.h"
#include "helper.h"

#include <Wire.h>

extern "C" void app_main() {
    initApp();
}

#define SDA_PIN 25
#define SCL_PIN 26

SystemMode mode;

void setup() {
    mode = core.readMode();

    switch (mode) {
        case SystemMode::DEBUG: {
            // setup same as in normal,
            // just pass additional debug overhead
            logger.setMinLevel(LogLevel::DEBUG);

            wifi.setupNormal();

            espnow.init();
            espnow.registerPeer(gpsMacAddress);
            break;
        }

        case SystemMode::NORMAL: {
            wifi.setupNormal();

            espnow.init();
            espnow.registerPeer(gpsMacAddress);

            Wire.begin(SDA_PIN, SCL_PIN);

            helper.initMPU(mpu[0]);
            // helper.initMPU(mpu[1]);

            logger.debug(BOARD_NAME, "testing MPU6050 connections...");
            if (!helper.checkMPU(mpu[0], "MPU 1")) { // || !helper.checkMPU(mpu[1], "MPU 2")) {
                logger.crit(BOARD_NAME, "failed to init");

                esp_restart(); // or handle it differently?
            }

            logger.debug(BOARD_NAME, "updating internal sensor offsets...");
            helper.setOffsets(mpu[0], 0, 0, 0, 0, 0, 0);
            // helper.setOffsets(mpu[1], 0, 0, 0, 0, 0, 0);

            helper.printOffsets(mpu[0], "MPU 1");
            // helper.printOffsets(mpu[1], "MPU 2");
            break;
        }

            // case SystemMode::MAINT: {
            //     wifi.setupMaint(maintSSID);
            //     break;
            // }

            // case SystemMode::FAILSAFE: {
            //     wifi.setupFailsafe(failsafeSSID);

            //     espnow.init();
            //     espnow.registerPeer(gpsMacAddress);
            //     break;
            // }

        default: {
            core.fallbackReboot(SystemMode::DEBUG);
        }
    }
}

void loop() {
    switch (mode) {
        case SystemMode::NORMAL: {
            for (size_t i = 0; i < mpuCount; i++) {
                mpu[i].getMotion6(&sample[i].accelX, &sample[i].accelY, &sample[i].accelZ,
                                  &sample[i].gyroX, &sample[i].gyroY, &sample[i].gyroZ);
            }

            for (size_t i = 0; i < mpuCount; i++) {
                const auto& s = sample[i];
                logger.info(BOARD_NAME, "MPU[%u] Accel x: %d | y: %d | z: %d",
                            static_cast<unsigned>(i), s.accelX, s.accelY, s.accelZ);
                logger.info(BOARD_NAME, "MPU[%u] Gyros x: %d | y: %d | z: %d",
                            static_cast<unsigned>(i), s.gyroX, s.gyroY, s.gyroZ);
            }
            delay(100);

            break;
        }

        case SystemMode::DEBUG: {
            logger.debug("board", "new loop");
            break;
        }

            // case SystemMode::MAINT: {
            //     // TODO: add maint
            //     break;
            // }

            // default: {
            //     // TODO: add failsafe
            //     // can move failsafe to default,
            //     // since not having mode should be handled in setup
            //     break;
            // }
    }
}
