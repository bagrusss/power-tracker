#include "McStateMachine.h"

#include "states/mc/ConnectingWifiState.h"
#include "states/mc/IdleState.h"
#include "states/mc/SetupWifiState.h"
#include "states/mc/SettingsState.h"
#include "states/mc/WarningState.h"
#include "states/mc/OtaUpdatingState.h"

McStateMachine::McStateMachine(Context *const context)
    : StateMachine<State>(), context(context)
{
    context->otaInstaller->addListener(this);

    states = {
        new ConnectingWifiState(this, context), // 0 - StateType::ConnectingWifi
        new IdleState(this, context),           // 1 - StateType::Idle
        new SetupWifiState(this, context),      // 2 - StateType::SetupWifi
        new SettingsState(this, context),       // 3 - StateType::Settings
        new WarningState(this, context),        // 4 - StateType::Warning
        new OtaUpdatingState(this, context),    // 5 - StateType::OtaUpdating
    };
}

McStateMachine::~McStateMachine()
{
    context->otaInstaller->removeListener(this);
}

void McStateMachine::onUpgradeStart()
{
    switchState(StateType::OtaUpdating);
}

void McStateMachine::onUpgradeEnd(const bool success)
{
    if (!success)
    {
        switchState(StateType::Idle);
    }
}

void McStateMachine::switchState(const size_t stateId)
{
    if (stateId >= states.size()) return;

    State *const newState = states[stateId];

    if (newState && currentState != newState)
    {
        if (currentState)
        {
            currentState->onLeft();
        }

        setCurrentState(newState);
        newState->onEnter();
    }
}
