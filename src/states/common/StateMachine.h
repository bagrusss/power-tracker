#pragma once

#include <vector>
#include <Arduino.h>
#include <GSON.h>
#include <SettingsAsync.h>

class StateSwitcher
{
public:
    virtual ~StateSwitcher() = default;
    virtual void switchState(const size_t stateId) = 0;
};

template <typename StateT>
class StateMachine : public StateSwitcher
{
public:
    virtual ~StateMachine()
    {
        for (StateT *s : states)
        {
            delete s;
        }
        states.clear();
    }

    void handle() const
    {
        if (currentState)
        {
            currentState->handle();
        }
    }

    void buildUI(sets::Builder &b) const
    {
        if (currentState)
        {
            currentState->buildUi(b);
        }
    }

    void updateUi(sets::Updater &upd) const
    {
        if (currentState)
        {
            currentState->updateUi(upd);
        }
    }

    StateT *getCurrentState() const
    {
        return currentState;
    }

protected:
    StateT *currentState = nullptr;
    std::vector<StateT *> states;

    void setCurrentState(StateT *const state)
    {
        currentState = state;
    }
};
