#define WIRELESS_USE_ESPNOW

#include "atria/core.h"
#include "atria/wireless.h"

#include <SparkFun_u-blox_GNSS_v4.h>
#include <Wire.h>

extern "C" void app_main() {
    initApp();
}

#define SDA_PIN 25
#define SCL_PIN 26
#define I2C_FREQ_HZ 400000
#define GPS_HZ_POLL 25

SystemMode mode;

SFE_UBLOX_GNSS myGNSS;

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
            Wire.setClock(I2C_FREQ_HZ);

            while (!myGNSS.begin(Wire)) {
                logger.err(BOARD_NAME, "u-blox GNSS not detected over Wire");
                logger.warn(BOARD_NAME, "retrying....");
                delay(1000);
            }

            // Keep I2C traffic focused on UBX rather than ASCII NMEA chatter
            myGNSS.setI2COutput(COM_TYPE_UBX);

            // Request 25 Hz navigation rate and keep I2C polling wait short
            myGNSS.setNavigationFrequency(GPS_HZ_POLL);
            myGNSS.setI2CpollingWait(10);

            logger.info(BOARD_NAME, "u-blox GNSS connected!");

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
            // TODO: add normal

            if (myGNSS.getNAVPVT()) {
                int32_t lat = myGNSS.getLatitude();    // degrees * 10^-7
                int32_t lon = myGNSS.getLongitude();   // degrees * 10^-7
                int32_t alt = myGNSS.getAltitudeMSL(); // mm above MSL

                logger.info(BOARD_NAME, "lat: %li | lon: %li | alt(MSL): %limm", lat, lon, alt);
            }
            delay(5);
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
