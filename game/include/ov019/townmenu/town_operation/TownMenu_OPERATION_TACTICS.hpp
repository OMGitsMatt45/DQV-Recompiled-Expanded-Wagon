#pragma once
#include <globaldefs.h>
#include "main/status/Wagon.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: tactics of the party members
struct TownMenu_OPERATION_TACTICS : menu::MenuBase {
    char playerList_[wagon::total + 1]; // -1 terminated
    unsigned char mode_; // 0: character selection, 1: tactics selection
    unsigned char prevMode_;
    unsigned char charaCount_;
    menu::MenuItem tacticsItem_;
    menu::MenuItem charaItem_;
    CursorMoveGridLoop navigator_;

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void loadActiveTactics();
    void applyTactics();
};

extern TownMenu_OPERATION_TACTICS gTownMenu_OPERATION_TACTICS;
