#include "troops-sent-event.h"

#include "language.h"
#include "string-helpers.h"
#include "engine/eeventdata.h"
#include "engine/game-board.h"
#include "fileIO/save-archive.h"
#include "send-troops-event.h"

TroopsSentEvent::TroopsSentEvent(
        const eCityId cid,
        const eGameEventBranch branch,
        GameBoard& board) :
    PlayerConquestEventBase(cid, eGameEventType::troopsSent,
                            branch, board) {}

void TroopsSentEvent::initialize(
        const eEnlistedForces& forces,
        const stdsptr<WorldCity>& city,
        const stdsptr<WorldCity>& rivalCity) {
    mForces = forces;
    mCity = city;
    mRivalCity = rivalCity;
}

void TroopsSentEvent::trigger() {
    removeArmyEvent();
    removeConquestEvent();
    if(!mCity) return;
    if(!mRivalCity) return;

    const int enemyStr = mRivalCity->troops();
    const int str = mCity->troops() + mForces.strength();

    const double killFrac = std::clamp(0.5*enemyStr/str, 0., 1.);
    mForces.kill(killFrac);
    const int t = mCity->troops();
    mCity->setTroops((1 - 0.5*killFrac)*t);

    const bool defended = str > enemyStr;

    const auto me = mainEvent<SendTroopsEvent>();
    if(defended) {
        me->won();
    } else {
        me->lost();
    }

    planArmyReturn();
}

void TroopsSentEvent::serializeFields(SaveArchive& ar) {
    PlayerConquestEventBase::serializeFields(ar);
    ar.worldCityField("rivalCity", gameBoard(), mRivalCity);
}

std::string TroopsSentEvent::longName() const {
    return Language::zeusText(290, 6);
}
