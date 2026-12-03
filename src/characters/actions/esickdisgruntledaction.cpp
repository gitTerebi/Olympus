#include "esickdisgruntledaction.h"

#include "../echaracter.h"
#include "buildings/ehousebase.h"
#include "epatrolmoveaction.h"
#include "move-around-action.h"
#include "fileIO/save-archive.h"

eSickDisgruntledAction::eSickDisgruntledAction(eCharacter* const c,
                                             eHouseBase* const house) :
    eActionWithComeback(c, house ? house->centerTile() : nullptr,
                        eCharActionType::sickDisgruntledAction),
    mBuilding(house) {
    setFinishOnComeback(true);
}

bool eSickDisgruntledAction::decide() {
    const bool r = eActionWithComeback::decide();
    if(r) return r;
    if(mGoBackNext) {
        goBackDecision();
    } else {
        patrol();
        mGoBackNext = true;
    }
    return true;
}

void eSickDisgruntledAction::serializeFields(SaveArchive& ar) {
    eActionWithComeback::serializeFields(ar);
    ar.buildingAsField("building", &board(), mBuilding);
    ar.field("goBackNext", mGoBackNext);
    ar.field("sickDisgruntledStage", mStage);
}

void eSickDisgruntledAction::resumeFromSavedState() {
    switch(mStage) {
    case eSickDisgruntledActionStage::idle:
        eActionWithComeback::resumeFromSavedState();
        break;
    case eSickDisgruntledActionStage::patrolling:
        patrol();
        break;
    case eSickDisgruntledActionStage::goingBack:
        goBackDecision();
        break;
    }
}

void eSickDisgruntledAction::patrol() {
    const auto c = character();
    mStage = eSickDisgruntledActionStage::patrolling;
    if(!c) return;
    const auto t = c->tile();
    if(!t) return;
    c->setActionType(eCharacterActionType::walk);
    if(t->hasRoad()) {
        const auto a = e::make_shared<ePatrolMoveAction>(
                           c, true,
                           WalkableObject::sCreateRoad());
        a->setMaxWalkDistance(50);
        setCurrentAction(a);
    } else {
        auto walkable = WalkableObject::sCreateDefault();
        if(const auto ub = t->underBuilding()) {
            walkable = WalkableObject::sCreateRect(ub, walkable);
        }

        const auto a = e::make_shared<MoveAroundAction>(
                           c, t->x(), t->y(),
                           WalkableObject::sCreateDefault());
        a->setTime(5000);
        a->setMaxDistance(8);
        setCurrentAction(a);
    }
}

void eSickDisgruntledAction::goBackDecision(const stdsptr<WalkableObject>& w) {
    mStage = eSickDisgruntledActionStage::goingBack;
    if(mBuilding) goBack(mBuilding.get(), w);
    else setState(eCharacterActionState::finished);
}
