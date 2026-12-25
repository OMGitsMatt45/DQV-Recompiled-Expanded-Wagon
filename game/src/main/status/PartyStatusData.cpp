#pragma ipa file
#include "main/status/PartyStatus.hpp"

inline bool status::HaveStatus::isBattleNpc() const
{
    return playerType_ == TYPE_BATTLENPC;
}

inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus()
{
    return haveStatus_;
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }

inline bool status::HaveStatus::isPlayer() const
{
    bool flag = false;
    unsigned char type = (unsigned char)playerType_ + 0xff;
    if (type <= 4 && ((1 << type) & 0x13)) {
        flag = true;
    }
    return flag;
}

inline bool status::HaveStatus::isNoBattleNpc() const
{
    return playerType_ == TYPE_NOBATTLENPC;
}

THUMB status::PartyStatusData::PartyStatusData()
{
}

THUMB status::PartyStatusData::~PartyStatusData()
{
}

THUMB void status::PartyStatusData::clear()
{
    for (int i = 0; i < wagon::total; i++) {
        playerStatusFlag_[i].clear();
    }
    for (int i = 0; i < CARRIAGE_OUTSIDE_MAX; i++) {
        orderOutside_[i] = -1;
    }
    for (int i = 0; i < CARRIAGE_INSIDE_MAX; i++) {
        orderInside_[i] = -1;
    }
    for (int i = 0; i < CARRIAGE_BACKSIDE_MAX; i++) {
        orderBackside_[i] = -1;
    }
}

THUMB bool status::PartyStatusData::add(int playerIndex, bool flag)
{
    const int first = flag ? 0 : wagon::regular;
    const int end = flag ? wagon::regular : wagon::total;
    for (int i = first; i < end; ++i) {
        if (!playerStatusFlag_[i].check(1)) {
            setPlayerStatus(i, playerIndex);
            return true;
        }
    }
    return false;
}

THUMB void status::PartyStatusData::del(int index)
{
    int ctrlIndex = getOrder(index);
    if (ctrlIndex == -1) {
        return;
    }
    playerStatus_[ctrlIndex].cleanup();
    playerStatusFlag_[ctrlIndex].clear();
    delOrder(index);
}

THUMB void status::PartyStatusData::store(int index)
{
    int ctrlIndex = getOrder(index);
    if (ctrlIndex == -1) {
        return;
    }
    playerStatus_[ctrlIndex].cleanup();
}

THUMB void status::PartyStatusData::setPlayerStatus(int index, int playerIndex)
{
    playerStatus_[index].setup(playerIndex);
    playerStatusFlag_[index].set(1);
    addOrder(index);
}

THUMB void status::PartyStatusData::addOrder(int ctrlIndex)
{
    if (isNormalNpc(ctrlIndex)) {
        for (int i = 0; i < CARRIAGE_BACKSIDE_MAX; i++) {
            if (orderBackside_[i] == -1) {
                orderBackside_[i] = ctrlIndex;
                return;
            }
        }
    }
    for (int i = 0; i < CARRIAGE_OUTSIDE_MAX; i++) {
        if (orderOutside_[i] == -1) {
            orderOutside_[i] = ctrlIndex;
            return;
        }
    }
    for (int i = 0; i < CARRIAGE_INSIDE_MAX; i++) {
        if (orderInside_[i] == -1) {
            orderInside_[i] = ctrlIndex;
            return;
        }
    }
}

THUMB void status::PartyStatusData::delOrder(int index)
{
    int idx = 0;
    int count0 = getOutsideCount();
    for (int i = 0; i < count0; i++) {
        if (idx == index) {
            orderOutside_[i] = -1;
        }
        idx++;
    }
    for (int i = 0; i < CARRIAGE_OUTSIDE_MAX - 1; i++) {
        if (orderOutside_[i] == -1) {
            dss::swap(&orderOutside_[i], &orderOutside_[i + 1]);
        }
    }
    int count1 = getInsideCount();
    for (int i = 0; i < count1; i++) {
        if (idx == index) {
            orderInside_[i] = -1;
        }
        idx++;
    }
    for (int i = 0; i < CARRIAGE_INSIDE_MAX - 1; i++) {
        if (orderInside_[i] == -1) {
            dss::swap(&orderInside_[i], &orderInside_[i + 1]);
        }
    }
    int count2 = getBackCount();
    for (int i = 0; i < count2; i++) {
        if (idx == index) {
            orderBackside_[i] = -1;
        }
        idx++;
    }
    for (int i = 0; i < CARRIAGE_BACKSIDE_MAX - 1; i++) {
        if (orderBackside_[i] == -1) {
            dss::swap(&orderBackside_[i], &orderBackside_[i + 1]);
        }
    }
}

THUMB int status::PartyStatusData::getOrder(int index)
{
    if (index < 0) {
        return -1;
    }
    const int outside = getOutsideCount();
    if (index < outside) {
        return orderOutside_[index];
    }
    index -= outside;
    const int inside = getInsideCount();
    if (index < inside) {
        return orderInside_[index];
    }
    index -= inside;
    return index < getBackCount() ? orderBackside_[index] : -1;
}

THUMB int status::PartyStatusData::getOutsideOrder(int index)
{
    return orderOutside_[index];
}

THUMB int status::PartyStatusData::getInsideOrder(int index)
{
    return orderInside_[index];
}

THUMB int status::PartyStatusData::getBacksideOrder(int index)
{
    return orderBackside_[index];
}

THUMB void status::PartyStatusData::reorder(int ctrl0, int ctrl1, int ctrl2, int ctrl3)
{
    // Indices refer to the old formation. Resolve all of them before
    // moving anyone. Never promote a rear guest or duplicate a member.
    const int requested[CARRIAGE_OUTSIDE_MAX] = { ctrl0, ctrl1, ctrl2, ctrl3 };
    const int count = getCountForReorder();
    int front[CARRIAGE_OUTSIDE_MAX];
    int reserve[CARRIAGE_INSIDE_MAX];
    bool selected[wagon::total] = {};
    int frontCount = 0;
    for (int index : requested) {
        if (index < 0 || index >= count) {
            continue;
        }
        const int ctrl = getOrder(index);
        if (ctrl >= 0 && ctrl < wagon::total && !selected[ctrl]) {
            front[frontCount++] = ctrl;
            selected[ctrl] = true;
        }
    }
    if (frontCount == 0 || count - frontCount > CARRIAGE_INSIDE_MAX) {
        return;
    }
    int reserveCount = 0;
    for (int i = 0; i < count; ++i) {
        const int ctrl = getOrder(i);
        if (ctrl < 0 || ctrl >= wagon::total) {
            return;
        }
        if (!selected[ctrl]) {
            reserve[reserveCount++] = ctrl;
        }
    }
    for (int i = 0; i < CARRIAGE_OUTSIDE_MAX; ++i) {
        orderOutside_[i] = i < frontCount ? front[i] : -1;
    }
    for (int i = 0; i < CARRIAGE_INSIDE_MAX; ++i) {
        orderInside_[i] = i < reserveCount ? reserve[i] : -1;
    }
}

THUMB int status::PartyStatusData::getCount()
{
    int count = getOutsideCount();
    count += getInsideCount();
    return count + getBackCount();
}

THUMB int status::PartyStatusData::getCountForReorder()
{
    int count = getOutsideCount();
    return count + getInsideCount();
}

THUMB int status::PartyStatusData::getOutsideCount()
{
    int count = 0;
    for (int i = 0; i < CARRIAGE_OUTSIDE_MAX; i++) {
        if (orderOutside_[i] != -1) {
            count++;
        }
    }
    return count;
}

THUMB int status::PartyStatusData::getInsideCount()
{
    int count = 0;
    for (int i = 0; i < CARRIAGE_INSIDE_MAX; i++) {
        if (orderInside_[i] != -1) {
            count++;
        }
    }
    return count;
}

THUMB int status::PartyStatusData::getBackCount()
{
    int count = 0;
    for (int i = 0; i < CARRIAGE_BACKSIDE_MAX; i++) {
        if (orderBackside_[i] != -1) {
            count++;
        }
    }
    return count;
}

THUMB bool status::PartyStatusData::isCarriageOut(int ctrl)
{
    for (int i = 0; i < CARRIAGE_OUTSIDE_MAX; i++) {
        if (orderOutside_[i] != -1 && ctrl == orderOutside_[i]) {
            return true;
        }
    }
    return false;
}

THUMB bool status::PartyStatusData::isCarriageIn(int ctrl)
{
    for (int i = 0; i < CARRIAGE_INSIDE_MAX; i++) {
        if (orderInside_[i] != -1 && ctrl == orderInside_[i]) {
            return true;
        }
    }
    return false;
}

THUMB bool status::PartyStatusData::isCarriageBack(int ctrl)
{
    for (int i = 0; i < CARRIAGE_BACKSIDE_MAX; i++) {
        if (orderBackside_[i] != -1 && ctrl == orderBackside_[i]) {
            return true;
        }
    }
    return false;
}

THUMB bool status::PartyStatusData::isPlayer(int ctrl)
{
    if (getPlayerStatusForCtrl(ctrl).getHaveStatusInfo().getHaveStatus().isPlayer() != false) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusData::isBattleNpc(int ctrl)
{
    if (getPlayerStatusForCtrl(ctrl).getHaveStatusInfo().getHaveStatus().isBattleNpc()) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusData::isNormalNpc(int ctrl)
{
    if (getPlayerStatusForCtrl(ctrl).getHaveStatusInfo().getHaveStatus().isNoBattleNpc()) {
        return true;
    }
    return false;
}

THUMB status::PlayerStatus& status::PartyStatusData::getPlayerStatusForCtrl(int ctrl)
{
    return playerStatus_[ctrl];
}

THUMB void status::PartyStatusData::setOutsideOrder(int index, int val)
{
    orderOutside_[index] = val;
}

THUMB void status::PartyStatusData::setInsideOrder(int index, int val)
{
    orderInside_[index] = val;
}

THUMB void status::PartyStatusData::setBacksideOrder(int index, int val)
{
    orderBackside_[index] = val;
}
