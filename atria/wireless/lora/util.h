#pragma once

#include <cstddef>
#include <cstdint>

class LoraUtil {
  public:
    void setup();
    bool send(const void* data, size_t len, uint32_t timeoutMs = 1000);
    bool receive(uint32_t timeoutMs = 1000);

  private:
    bool busy = false;
};
extern LoraUtil lora;
