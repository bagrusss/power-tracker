#pragma once

#include <INA228.h>

#include "api/PowerMonitor.h"

class Ina228Impl : public PowerMonitor
{
public:
    Ina228Impl(
        const uint8_t address = 0x40,
        const float rShunt = 0.005,
        const float maxCurrent = 10);
    ~Ina228Impl();

    bool begin(const uint8_t &sdaPin,
               const uint8_t &sclPin) override;
    const float maxVoltage() override;

    float measureCurrent() override;
    float measureVoltage() override;
    float measureShuntVoltage() override;
    float measurePower() override;

    InaType getType() const override { return InaType::INA228; }

private:
    INA228 *const ina;
};
