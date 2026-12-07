#define WIRELESS_USE_ALL

#include "atria/core.h"
#include "atria/wireless.h"

extern "C" void app_main() {
    initApp();
}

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

            lora.setup();
            break;
        }

        case SystemMode::NORMAL: {
            wifi.setupNormal();

            espnow.init();
            espnow.registerPeer(gpsMacAddress);

            lora.setup();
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
