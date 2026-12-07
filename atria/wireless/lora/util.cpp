#include "util.h"

#include "atria/utils/logger.h"
#include "atria/utils/retry.h"
#include "pinout.h"

#include <RadioLib.h>
#include <SPI.h>

#define MODULE_NAME "lora"
#define LORA_RADIO "LR1121"

SPIClass loraSPI(HSPI);
LR1121 radio = new Module(LORA_CS, LORA_IRQ, LORA_RST, LORA_BUSY, loraSPI);

namespace {
    void loraLock(void) {
        volatile bool transmissionLocked = false;
    }
}; // namespace

// clang-format off
    static const uint32_t rfswitch_dio_pins[] = {
        RADIOLIB_LR11X0_DIO5, 
        RADIOLIB_LR11X0_DIO6, 
        RADIOLIB_NC, 
        RADIOLIB_NC, 
        RADIOLIB_NC
    };

    static const Module::RfSwitchMode_t rfswitch_table[] = {
        { LR11x0::MODE_STBY,  { LOW,  LOW }  },
        { LR11x0::MODE_RX,    { HIGH, LOW }  },
        { LR11x0::MODE_TX,    { LOW,  HIGH } },
        { LR11x0::MODE_TX_HP, { LOW,  HIGH } },
        { LR11x0::MODE_TX_HF, { LOW,  LOW }  },
        { LR11x0::MODE_GNSS,  { LOW,  LOW }  },
        { LR11x0::MODE_WIFI,  { LOW,  LOW }  },
        END_OF_MODE_TABLE,
    };
// clang-format on

void LoraUtil::setup() {
// idk what this exactly does... but it was in the lora example
#if defined(ESP8266) || defined(ESP32)
    ICACHE_RAM_ATTR
#endif

    // set to correct voltage
    radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V8;

    // some woodoo stuff to make the example work
    pinMode(LORA_CS, OUTPUT);
    digitalWrite(LORA_CS, HIGH);
    loraSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI);

    logger.info(MODULE_NAME, "initializing LR1121");

    ConfigLoRa_t config;
    config.frequency = RADIOLIB_UNIT_MEGA(868);

    retry(5, 5000, [&]() {
        int state = radio.begin(config);
        if (state != RADIOLIB_ERR_NONE) {
            logger.err(MODULE_NAME, "failed to init %s, error code: %i", LORA_RADIO, state);
            return false;
        }
        return true;
    });
    logger.info(MODULE_NAME, "%s successfully init", LORA_RADIO);

    radio.setRfSwitchTable(rfswitch_dio_pins, rfswitch_table);

    radio.setIrqAction(loraLock);
}

LoraUtil lora;
