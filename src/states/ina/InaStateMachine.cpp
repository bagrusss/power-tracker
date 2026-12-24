#include "InaStateMachine.h"

#include "InaIdleState.h"
#include "InaTrackingState.h"
#include "InaStateMachines.h"

InaStateMachine::InaStateMachine(Context *const context, uint8_t sensorAddress)
    : StateMachine<InaState>(), context(context), sensorAddress(sensorAddress)
{
    states.resize((size_t)InaStateType::SIZE, nullptr);
    switchState((size_t)InaStateType::Idle);
}

InaStateMachine::~InaStateMachine() = default;

void InaStateMachine::switchState(const size_t stateId)
{
    InaState *newState = nullptr;

    if (stateId < (size_t)InaStateType::SIZE)
    {
        newState = createState((InaStateType)stateId);
    }

    if (newState && getCurrentState() != newState)
    {
        if (getCurrentState())
        {
            getCurrentState()->onLeft();
        }
        setCurrentState(newState);
        getCurrentState()->onEnter();

        context->logger->printf("INA 0x%02X new state: %d | %s, free heap: %d\n", sensorAddress, stateId, getCurrentState()->getDescription(), context->board->getFreeHeap());
        context->inaMachines->notifySensorStatusChanged(sensorAddress, isBusy());
    }
}

bool InaStateMachine::isBusy() const
{
    return currentState != nullptr && currentState == states[(size_t)InaStateType::Tracking];
}

uint8_t InaStateMachine::getSensorAddress() const
{
    return sensorAddress;
}

InaState *const InaStateMachine::createState(InaStateType stateType)
{
    InaState *newState = nullptr;

    PowerMonitor* sensor = nullptr;
    auto it = context->monitors->find(sensorAddress);
    if (it != context->monitors->end() && it->second && it->second->isPrepared()) {
        sensor = it->second.get();
    }

    switch (stateType)
    {
    case InaStateType::Idle:
        if (!states[(size_t)InaStateType::Idle])
        {
            states[(size_t)InaStateType::Idle] = new InaIdleState(this, context, sensor);
        }
        newState = states[(size_t)InaStateType::Idle];
        break;
    case InaStateType::Tracking:
        if (!states[(size_t)InaStateType::Tracking])
        {
            states[(size_t)InaStateType::Tracking] = new InaTrackingState(this, context, sensor);
        }
        newState = states[(size_t)InaStateType::Tracking];
        break;
    default:
        context->logger->printf("InaStateMachine cannot create state %d\n", (uint8_t)stateType);
        return nullptr;
    }

    return newState;
}