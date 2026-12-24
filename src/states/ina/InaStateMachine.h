#pragma once

#include "InaState.h"
#include "../common/StateMachine.h"
#include "../mc/State.h"

class Context;

class InaStateMachine : public StateMachine<InaState>
{
public:
    InaStateMachine(Context *const context, uint8_t sensorAddress);
    virtual ~InaStateMachine();

    void switchState(const size_t stateId) override;

    bool isBusy() const;

    uint8_t getSensorAddress() const;

private:
    Context *const context;
    uint8_t sensorAddress;

    InaState *const createState(InaStateType stateType);
};
