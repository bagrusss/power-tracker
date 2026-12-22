#include "Ina228Impl.h"

#define INA_228_V_LIMIT 85.0f

Ina228Impl::Ina228Impl(
    const uint8_t address,
    const float rShunt,
    const float maxCurrent) : PowerMonitor(), ina(new INA228(rShunt, maxCurrent, address)) {}

Ina228Impl::~Ina228Impl()
{
    delete ina;
}

bool Ina228Impl::begin(const uint8_t &sdaPin,
                       const uint8_t &sclPin)
{
    auto result = ina->begin(sdaPin, sclPin);
    if (result)
    {
        // настройки как у INA226/231: усреднение x4, выборка ~1100 мкс
        ina->setAveraging(INA228_AVG_X4);
        ina->setConvTime(INA228_VBUS, INA228_CONV_1052US);
        ina->setConvTime(INA228_VSHUNT, INA228_CONV_1052US);
    }
    return result;
}

const float Ina228Impl::maxVoltage()
{
    return INA_228_V_LIMIT;
}

float Ina228Impl::measureCurrent()
{
    return ina->getCurrent();
}

float Ina228Impl::measureVoltage()
{
    return ina->getVoltage();
}

float Ina228Impl::measureShuntVoltage()
{
    return ina->getShuntVoltage();
}

float Ina228Impl::measurePower()
{
    return ina->getPower();
}
