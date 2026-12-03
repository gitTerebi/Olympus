#ifndef ESICKDISGRUNTLEDACTION_H
#define ESICKDISGRUNTLEDACTION_H

#include "eactionwithcomeback.h"

class eHouseBase;
class SaveArchive;

enum class eSickDisgruntledActionStage {
    idle, patrolling, goingBack
};

class eSickDisgruntledAction : public eActionWithComeback {
public:
    eSickDisgruntledAction(eCharacter* const c,
                           eHouseBase* const house);

    bool decide() override;
protected:
    void serializeFields(SaveArchive& ar) override;
    void resumeFromSavedState() override;
    void patrol();
    void goBackDecision(const stdsptr<WalkableObject>& w =
                            WalkableObject::sCreateRoadAvenue());

    stdptr<eHouseBase> mBuilding;

    bool mGoBackNext = false;
    eSickDisgruntledActionStage mStage = eSickDisgruntledActionStage::idle;
};

#endif // ESICKDISGRUNTLEDACTION_H
