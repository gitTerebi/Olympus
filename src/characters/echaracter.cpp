#include "echaracter.h"

#include "engine/game-board.h"
#include "engine/eprovide.h"
#include "engine/etile.h"

#include "actions/character-finish-actions.h"
#include "actions/edieaction.h"
#include "actions/fight-action.h"

#include "gods/god.h"
#include "heroes/ehero.h"
#include "audio/sounds.h"
#include "fileIO/save-archive.h"

#include "esoldier.h"
#include "soldier-banner.h"

#include "engine/vanilla-stats.h"

eCharacter::eCharacter(GameBoard& board,
                       const eCharacterType type) :
    eObject(board), eCharacterBase(type),
    mSeedId(Rand::rand()),
    mProvide(eProvide::none) {
    getBoard().registerCharacter(this);
}

void eCharacter::setCityId(const eCityId i) {
    eCharacterBase::setCityId(i);
    VanillaStats::applyForCity(*this, getBoard());
}

eCharacter::~eCharacter() {
    ownerBoard().unregisterCharacter(this);
}

GameBoard& eCharacter::ownerBoard() const {
    if(!getBoard().registerBuildingsEnabled()) return getBoard();
    if(mTile) return mTile->board();
    return getBoard();
}

bool eCharacter::canFight(eCharacter* const c) {
    if(dead()) return false;
    const auto ct = c->type();
    const auto t = type();
    if((t == eCharacterType::hunter &&
        (ct == eCharacterType::boar ||
         ct == eCharacterType::deer)) ||
        (ct == eCharacterType::hunter &&
         (t == eCharacterType::boar ||
          t == eCharacterType::deer))) {
    } else {
        if(!eTeamIdHelpers::isEnemy(teamId(), c->teamId())) return false;
    }
    if(attack() == 0 && c->attack() == 0) return false;
    const auto at = actionType();
    if(at == eCharacterActionType::fight ||
       at == eCharacterActionType::fight2) return false;
    if(t == eCharacterType::disgruntled) {
        if(ct == eCharacterType::watchman ||
           ct == eCharacterType::eliteCitizen) return true;
        else if(Rand::rand() % 10) return false;
    }
    if(isSoldier()) {
        if(ct == eCharacterType::watchman) return true;
        else if(Rand::rand() % 10) return false;
    }
    if(ct == eCharacterType::boar ||
       ct == eCharacterType::deer) {
        const bool h = t == eCharacterType::hunter;
        if(!h) return false;
        return at != eCharacterActionType::carry;
    }
    if(ct == eCharacterType::trailer) return false;
    if(ct == eCharacterType::ox) return false;
    if(ct == eCharacterType::horse) return false;
    if(ct == eCharacterType::cattle1) return false;
    if(ct == eCharacterType::cattle2) return false;
    if(ct == eCharacterType::cattle3) return false;
    if(ct == eCharacterType::chariot) return false;
    bool isGod;
    God::sCharacterToGodType(t, &isGod);
    if(isGod) return false;
    bool isHero = false;
    eHero::sCharacterToHeroType(t, &isHero);
    if(isHero) return false;
    bool isMonster1;
    eMonster::sCharacterToMonsterType(t, &isMonster1);
    bool isMonster2;
    eMonster::sCharacterToMonsterType(ct, &isMonster2);
    if(isMonster1 && isMonster2) return false;
    return true;
}

void eCharacter::provideToBuilding(eBuilding* const b) {
    const int r = b->provide(mProvide, mProvideCount);
    mProvideCount -= r;
}

void eCharacter::fight(eCharacter* const c) {
    pauseAction();
    const auto ff = std::make_shared<eChar_fightFinish>(
                        getBoard(), this);
    const auto fa = e::make_shared<FightAction>(this, c);
    fa->setFailAction(ff);
    fa->setFinishAction(ff);
    setAction(fa);
    mPlayFightSound = true;
}

void eCharacter::setPlayFightSound(const bool p) {
    mPlayFightSound = p;
}

void eCharacter::kill() {
    changeTile(nullptr);
}

void eCharacter::killWithCorpse() {
    beingKilled();
    const stdptr<eCharacter> c(this);
    const auto finish = std::make_shared<eChar_killWithCorpseFinish>(
                            getBoard(), this);
    if(type() == eCharacterType::hunter || eIsWildAnimal(type())) {
        getBoard().ifVisible(tile(), [this]() {
            eSounds::playDieSound(this);
        });
    } else {
        eSounds::playDieSound(this);
    }
    const auto a = e::make_shared<eDieAction>(this);
    a->setFailAction(finish);
    a->setFinishAction(finish);
    setAction(a);
}

double eCharacter::absX() const {
    if(!mTile) return mX;
    return mX + mTile->x();
}

double eCharacter::absY() const {
    if(!mTile) return mY;
    return mY + mTile->y();
}

eOrientation eCharacter::rotatedOrientation() const {
    auto& board = getBoard();
    const auto dir = board.direction();
    if(dir == eWorldDirection::N) {
        return mOrientation;
    } else if(dir == eWorldDirection::E) {
        switch(mOrientation) {
        case eOrientation::topRight:
            return eOrientation::topLeft;
        case eOrientation::right:
            return eOrientation::top;
        case eOrientation::bottomRight:
            return eOrientation::topRight;
        case eOrientation::bottom:
            return eOrientation::right;
        case eOrientation::bottomLeft:
            return eOrientation::bottomRight;
        case eOrientation::left:
            return eOrientation::bottom;
        case eOrientation::topLeft:
            return eOrientation::bottomLeft;
        case eOrientation::top:
            return eOrientation::left;
        }
    } else if(dir == eWorldDirection::S) {
        switch(mOrientation) {
        case eOrientation::topRight:
            return eOrientation::bottomLeft;
        case eOrientation::right:
            return eOrientation::left;
        case eOrientation::bottomRight:
            return eOrientation::topLeft;
        case eOrientation::bottom:
            return eOrientation::top;
        case eOrientation::bottomLeft:
            return eOrientation::topRight;
        case eOrientation::left:
            return eOrientation::right;
        case eOrientation::topLeft:
            return eOrientation::bottomRight;
        case eOrientation::top:
            return eOrientation::bottom;
        }
    } else { // if(dir == eWorldDirection::W) {
        switch(mOrientation) {
        case eOrientation::topRight:
            return eOrientation::bottomRight;
        case eOrientation::right:
            return eOrientation::bottom;
        case eOrientation::bottomRight:
            return eOrientation::bottomLeft;
        case eOrientation::bottom:
            return eOrientation::left;
        case eOrientation::bottomLeft:
            return eOrientation::topLeft;
        case eOrientation::left:
            return eOrientation::top;
        case eOrientation::topLeft:
            return eOrientation::topRight;
        case eOrientation::top:
            return eOrientation::right;
        }
    }
}

void eCharacter::changeTile(eTile* const t, const bool prepend) {
    const auto tsptr = ref<eCharacter>();
    if(mTile) mTile->removeCharacter(tsptr);
    mTile = t;
    if(t) t->addCharacter(tsptr, prepend);
    else deleteLater();
    if(t && mProvide != eProvide::none && mProvideCount > 0) {
        for(const int x : {-2, -1, 0, 1, 2}) {
            for(const int y : {-2, -1, 0, 1, 2}) {
                const auto tt = t->tileRel<eTile>(x, y);
                if(!tt) continue;
                if(const auto b = tt->underBuilding()) {
                    provideToBuilding(b);
                    if(mProvideCount <= 0) return;
                }
            }
        }
    }
}

void eCharacter::incTime(const int by) {
    if(deleteScheduled()) return;
    mTime += by;
    const auto at = actionType();
    if(mPlayFightSound &&
       (at == eCharacterActionType::fight ||
        at == eCharacterActionType::fight2)) {
        mSoundPlayTime += by;
        const int soundPlayTime = 500;
        if(mSoundPlayTime > soundPlayTime) {
            mSoundPlayTime -= soundPlayTime;
            const auto playFn = [&]() {
                if(!eSounds::canPlayCombatSound(this)) return;
                if(Rand::rand() % 2) {
                    eSounds::playHitSound(this);
                } else {
                    eSounds::playAttackSound(this);
                }
            };
            playFn();
        }
    }
    if(mAction) {
        if(mAction->state() != eCharacterActionState::running) {
            mAction.reset();
            changeTile(nullptr);
        } else {
            mAction->increment(by);
        }
    } else {
        changeTile(nullptr);
    }
}

void eCharacter::setOrientation(const eOrientation o) {
    mOrientation = o;
}

void eCharacter::setAction(const stdsptr<eCharacterAction>& a) {
    mAction = a;
}

void eCharacter::setActionType(const eCharacterActionType t) {
    mActionStartTime = textureTime();
    eCharacterBase::setActionType(t);
}

void eCharacter::setHasSecondaryTexture(const bool st) {
    mHasSecondaryTexture = st;
}

void eCharacter::setProvide(const eProvide p, const int n) {
    mProvide = p;
    mProvideCount = n;
}

bool eCharacter::takeDamage(const double a) {
    return takeDamage(a, nullptr);
}

bool eCharacter::takeDamage(const double a, eCharacter* const attacker) {
    if(dead()) return true;

    if(isGod()) {
        const bool allow = attacker && attacker->isImmortal();
        if(!allow) {
            return false;
        }
    }

    if(attacker) {
        const auto attackedSoldier = dynamic_cast<eSoldier*>(this);
        const auto attackerTile = attacker->tile();
        if(attackedSoldier && attackerTile) {
            const auto banner = attackedSoldier->banner();
            const bool attackerCanDivertInvasion =
                    attacker->isSoldier() || attacker->isImmortal();
            if(banner && banner->type() == eBannerType::enemy &&
               attackerCanDivertInvasion) {
                banner->noteAttackFrom(attackerTile->x(), attackerTile->y());
            }
        }
    }

    setHP(hp() - a);
    if(hp() <= 0) {
        killWithCorpse();
        return true;
    }
    return false;
}

bool eCharacter::takeMeleeDamage(const double a, eCharacter* const attacker) {
    if(isMonster()) {
        const bool allow = attacker &&
                           (attacker->isHero() ||
                            attacker->isMonster() ||
                            attacker->isGod());
        if(!allow) {
            return false;
        }
    }
    return takeDamage(a, attacker);
}

void eCharacter::pauseAction() {
    const auto ca = mAction;
    if(!ca) return;
    auto& p = mPausedActions.emplace_back();
    p.fA = ca->ref<eCharacterAction>();
    p.fAt = actionType();
    p.fO = orientation();
}

void eCharacter::restorePausedAction(const ePausedAction& p) {
    setAction(p.fA);
    setActionType(p.fAt);
    setOrientation(p.fO);
}

void eCharacter::resumeAction() {
    mPlayFightSound = false;
    if(mPausedActions.empty()) return;
    const auto p = mPausedActions.back();
    mPausedActions.pop_back();
    restorePausedAction(p);
}

void eCharacter::clearPausedActions() {
    if(mPausedActions.empty()) return;
    const auto p = mPausedActions.front();
    mPausedActions.clear();
    restorePausedAction(p);
}

ePlayerId eCharacter::playerId() const {
    const auto cid = cityId();
    auto& board = getBoard();
    return board.cityIdToPlayerId(cid);
}

eTeamId eCharacter::teamId() const {
    const auto pid = playerId();
    auto& board = getBoard();
    return board.playerIdToTeamId(pid);
}

std::shared_ptr<Texture> eCharacter::getTexture(
        const TextureCollection* const coll,
        const bool wrap, const bool reverse,
        const bool disappear) const {
    if(!coll) return nullptr;
    const int s = coll->size();
    if(s == 0) return nullptr;
    int t = textureTime() - actionStartTime();
    if(disappear && t >= s) return nullptr;
    if(reverse) t = s - t - 1;
    if(!wrap) t = std::clamp(t, 0, s - 1);
    const int texId = ((t % s) + s) % s;
    return coll->getTexture(texId);
}

void eCharacter::serializeFields(SaveArchive& ar) {
    eCharacterBase::serializeFields(ar);
    ar.field("ioId", mIOID);
    ar.field("visible", mVisible);
    ar.field("provide", mProvide);
    ar.field("provideCount", mProvideCount);
    ar.archiveField("tile", [this](SaveArchive& it) {
        it.tile(mTile, getBoard());
    });
    if(ar.reading() && mTile) {
        const auto sptr = ref<eCharacter>();
        mTile->addCharacter(sptr, false);
    }
    ar.field("orientation", mOrientation);
    ar.field("x", mX);
    ar.field("y", mY);
    ar.field("playFightSound", mPlayFightSound);
    ar.field("soundPlayTime", mSoundPlayTime);
    ar.field("time", mTime);
    ar.field("hasSecondaryTexture", mHasSecondaryTexture);
    ar.archiveField("action", [this](SaveArchive& it) {
        it.characterAction<eCharacterAction>(mAction, [this](const eCharActionType type) {
            return eCharacterAction::sCreate(this, type);
        });
    });
    if(ar.reading() &&
       (actionType() == eCharacterActionType::fight ||
        actionType() == eCharacterActionType::fight2)) {
        mPlayFightSound = true;
    }
    ar.field("actionStartTime", mActionStartTime);

    ar.arrayField("pausedActions", mPausedActions, [this](SaveArchive& itemAr, auto& a) {
        itemAr.field("at", a.fAt);
        itemAr.characterAction<eCharacterAction>(a.fA, [this](const eCharActionType type) {
            return eCharacterAction::sCreate(this, type);
        });
        itemAr.field("orientation", a.fO);
    });
}
