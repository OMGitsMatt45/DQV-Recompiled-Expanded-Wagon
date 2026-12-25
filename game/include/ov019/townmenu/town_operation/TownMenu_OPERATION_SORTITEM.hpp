#pragma once
#include <globaldefs.h>
#include "main/status/Wagon.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: item sorting
struct TownMenu_OPERATION_SORTITEM : menu::MenuBase {
    enum SORT_MODE {
        SORT_SACK = 0,
        SORT_ITEM = 1,
        SORT_END = 2,
    };

    short m_selectPlayer[wagon::total + 1];
    char m_selectPlayerCount;
    char m_mode;
    menu::MenuItem menuItem_;
    CursorMoveGridLoop navigator_;

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setSortMode(SORT_MODE mode);
    void boxUpSack();
    void boxUpItem();
};

extern TownMenu_OPERATION_SORTITEM gTownMenu_OPERATION_SORTITEM;
