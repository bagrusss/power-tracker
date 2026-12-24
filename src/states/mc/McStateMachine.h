#pragma once

#include "states/common/StateMachine.h"
#include "states/mc/State.h"
#include "ota/OtaInstaller.h"
#include "Context.h"

class McStateMachine : public StateMachine<State>, public OtaUpdaterCallback
{
public:
    McStateMachine(Context *const context);
    ~McStateMachine();

    void switchState(const size_t stateId) override;


    void onUpgradeStart() override;
    void onUpgradeProgress(const int progress) override {}
    void onUpgradeEnd(const bool success) override;

private:
    Context *const context;
};