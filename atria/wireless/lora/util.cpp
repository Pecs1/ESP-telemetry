#include "util.h"

#include "atria/utils/logger.h"
#include "atria/utils/retry.h"
#include "pinout.h"

#include <RadioLib.h>
#include <SPI.h>
#include <cstring>

#define MODULE_NAME "lora"
#define LORA_RADIO "LR1121"

namespace {
    SPIClass loraSPI(HSPI);
    LR1121 radio = new Module(LORA_CS, LORA_IRQ, LORA_RST, LORA_BUSY, loraSPI);

    volatile bool radioEventFlag = false;

    // idk what this exactly does... but it was in the lora example
#if defined(ESP8266) || defined(ESP32)
    ICACHE_RAM_ATTR
#endif

    void loraLock(void) {
        radioEventFlag = true;
    }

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

}; // namespace

void LoraUtil::setup() {
    // set to correct voltage
    radio.tcxoVoltage = RadioLibTCXOVoltage_t::Voltage1V8;

    // some woodoo stuff to make the example work
    pinMode(LORA_CS, OUTPUT);
    digitalWrite(LORA_CS, HIGH);
    loraSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI);

    logger.info(MODULE_NAME, "initializing %s", LORA_RADIO);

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

bool LoraUtil::send(const void* data, size_t len, uint32_t timeoutMs) {
    if (data == nullptr || len == 0 || len > 256 || busy) {
        return false;
    }

    uint8_t buf[256];
    memcpy(buf, data, len);

    busy = true;

    int state = radio.startTransmit(buf, len);
    if (state != RADIOLIB_ERR_NONE) {
        logger.err(MODULE_NAME, "transmission failed with code: %i", state);
        radio.finishTransmit();
        busy = false;
        return false;
    }

    uint32_t start = millis();
    while (!radioEventFlag) {
        if ((millis() - start) >= timeoutMs) {
            logger.err(MODULE_NAME, "transmit timeout after %lu ms",
                       static_cast<unsigned long>(timeoutMs));
            radio.finishTransmit();
            busy = false;
            return false;
        }
        delay(1);
    }

    radioEventFlag = false;
    radio.finishTransmit();
    busy = false;
    return true;
}

bool LoraUtil::receive(uint32_t timeoutMs) {
    if (busy) {
        return false;
    }

    busy = true;

    radioEventFlag = false;

    int16_t state = radio.startReceive();
    if (state != RADIOLIB_ERR_NONE) {
        logger.err(MODULE_NAME, "recieve failed with code: %i", state);
        radio.finishReceive();
        busy = false;
        return false;
    }

    uint32_t start = millis();
    while (!radioEventFlag) {
        if ((millis() - start) >= timeoutMs) {
            radio.finishReceive();
            radioEventFlag = false;

            busy = false;
            return false;
        }
        delay(1);
    }

    size_t packetLength = radio.getPacketLength();
    uint8_t buf[256];
    if (packetLength == 0 || packetLength > sizeof(buf)) {
        logger.err(MODULE_NAME, "invalid packet length: %u",
                   static_cast<unsigned int>(packetLength));
        radio.finishReceive();
        radioEventFlag = false;

        busy = false;
        return false;
    }

    state = radio.readData(buf, packetLength);
    radio.finishReceive();
    radioEventFlag = false;

    busy = false;

    if (state != RADIOLIB_ERR_NONE) {
        logger.err(MODULE_NAME, "readData failed with code: %i", state);
        return false;
    }

    // TODO: (for v2?) research better option to write the data
    Serial.write(buf, packetLength);
    return true;
}

LoraUtil lora;
