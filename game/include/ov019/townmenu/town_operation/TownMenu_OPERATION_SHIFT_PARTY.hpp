#pragma once
#include <globaldefs.h>
#include "main/status/Wagon.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: party order
struct TownMenu_OPERATION_SHIFT_PARTY : menu::MenuBase {
    int carriageEnable_;
    int enableEnter_;
    char selectChara_[wagon::total]; // members that can be ordered
    char selectCharaAllocation_[4];
    char npcPosition_;
    unsigned char selectCharaMaxCount_;
    unsigned char shiftPartyCharaCount_;
    menu::MenuItem menuItem_;
    CursorMoveGridLoop navigator_;

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectMember();
    void chengeChara();
};

extern TownMenu_OPERATION_SHIFT_PARTY gTownMenu_OPERATION_SHIFT_PARTY;
