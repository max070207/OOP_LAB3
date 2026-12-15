#include "robot.h"

#include <stdexcept>

#include "ability.h"
#include "status.h"
#include "area_strike.h"
#include "ranged_strike.h"
#include "heal.h"
#include "teleport.h"
#include "slow_status.h"
#include "overload_status.h"
#include "burning_status.h"
#include "shield_status.h"


const int kInteractionEnergyCost = 10;
const int kEnergyRegeneration = 10;
const int kHealthBonusPerRank = 20;
const int kEnergyBonusPerRank = 10;
const int kAttackBonusPerRank = 5;
const int kExperienceGrowthPerRank = 50;

Robot::Robot(Team team, int max_health, int attack, int max_energy, int speed, int vision_radius, int experience_to_rank_up) :
        team_(team),
        health_{max_health, max_health},
        energy_{max_energy, max_energy},
        experience_{experience_to_rank_up, 0},
        movement_points_{speed, speed},
        attack_(attack),
        vision_radius_(vision_radius),
        rank_(1),
        pending_rank_ups_(0) {
    if (attack <= 0) {
        throw std::invalid_argument("Attack value must be positive.");
    }
    if (vision_radius < 0) {
        throw std::invalid_argument("Vision radius cannot be negative.");
    }
}

Team Robot::GetTeam() const {
    return team_;
}

const BoundedValue& Robot::GetHealth() const {
    return health_;
}

const BoundedValue& Robot::GetEnergy() const {
    return energy_;
}

const BoundedValue& Robot::GetExperience() const {
    return experience_;
}

const BoundedValue& Robot::GetMovementPoints() const {
    return movement_points_;
}

int Robot::GetAttack() const {
    return attack_;
}

int Robot::GetVisionRadius() const {
    return vision_radius_;
}

int Robot::GetRank() const {
    return rank_;
}

int Robot::GetPendingRankUps() const {
    return pending_rank_ups_;
}

RobotState Robot::GetState() const {
    RobotState state{
        team_,
        {health_.GetMaximum(), health_.GetCurrent()},
        {energy_.GetMaximum(), energy_.GetCurrent()},
        {experience_.GetMaximum(), experience_.GetCurrent()},
        {movement_points_.GetMaximum(), movement_points_.GetCurrent()},
        attack_, vision_radius_, rank_, pending_rank_ups_, {}, {}
    };

    for (int i = 0; i < abilities_.Count(); ++i) {
        const Ability& ability = abilities_.Get(i);
        state.abilities.push_back({ability.GetType(), ability.GetParameters()});
    }
    for (int i = 0; i < statuses_.Count(); ++i) {
        const Status& status = statuses_.Get(i);
        state.statuses.push_back({status.GetType(), status.GetParameters()});
    }
    return state;
}

Robot::Robot(const RobotState& state) : Robot(state.team, state.health.maximum, state.attack, state.energy.maximum,
                state.movement_points.maximum, state.vision_radius, state.experience.maximum) {
    if ((state.team != Team::kAllies && state.team != Team::kEnemies) ||
        state.rank < 1 || state.pending_rank_ups < 0 || state.attack <= 0 || state.vision_radius < 0) {
        throw std::invalid_argument("Invalid robot state.");
    }

    auto restore_value = [](BoundedValue& value, const BoundedValueState& saved) {
        if (saved.maximum <= 0 || saved.current < 0 || saved.current > saved.maximum) {
            throw std::invalid_argument("Invalid bounded value in robot state.");
        }
        value = BoundedValue(saved.maximum, saved.current);
    };
    restore_value(health_, state.health);
    restore_value(energy_, state.energy);
    restore_value(experience_, state.experience);
    restore_value(movement_points_, state.movement_points);
    rank_ = state.rank;
    pending_rank_ups_ = state.pending_rank_ups;

    for (const AbilityState& saved : state.abilities) {
        if (saved.parameters.empty()) {
            throw std::invalid_argument("Missing ability parameters.");
        }
        std::unique_ptr<Ability> ability;
        const auto& p = saved.parameters;
        switch (saved.type) {
        case AbilityType::kAreaStrike:
            if (p.size() != 3) throw std::invalid_argument("Invalid area strike state.");
            ability = std::make_unique<AreaStrike>(p[0], p[1], p[2]); break;
        case AbilityType::kRangedStrike:
            if (p.size() != 3) throw std::invalid_argument("Invalid ranged strike state.");
            ability = std::make_unique<RangedStrike>(p[0], p[1], p[2]); break;
        case AbilityType::kHeal:
            if (p.size() != 2) throw std::invalid_argument("Invalid heal state.");
            ability = std::make_unique<::Heal>(p[0], p[1]); break;
        case AbilityType::kTeleport:
            if (p.size() != 2) throw std::invalid_argument("Invalid teleport state.");
            ability = std::make_unique<Teleport>(p[0], p[1]); break;
        default: throw std::invalid_argument("Unknown ability type.");
        }
        abilities_.Add(std::move(ability));
    }

    for (const StatusState& saved : state.statuses) {
        const auto& p = saved.parameters;
        std::unique_ptr<Status> status;
        switch (saved.type) {
        case StatusType::kSlow:
            if (p.size() != 1) throw std::invalid_argument("Invalid slow status state.");
            status = std::make_unique<SlowStatus>(p[0]); break;
        case StatusType::kOverload:
            if (p.size() != 1 || (p[0] != 0 && p[0] != 1)) throw std::invalid_argument("Invalid overload status state.");
            status = std::make_unique<OverloadStatus>(p[0] != 0); break;
        case StatusType::kBurning:
            if (p.size() != 2) throw std::invalid_argument("Invalid burning status state.");
            status = std::make_unique<BurningStatus>(p[0], p[1]); break;
        case StatusType::kShield:
            if (p.size() != 1) throw std::invalid_argument("Invalid shield status state.");
            status = std::make_unique<ShieldStatus>(p[0]); break;
        default: throw std::invalid_argument("Unknown status type.");
        }
        statuses_.Add(std::move(status), *this);
    }
}

bool Robot::IsAlive() const {
    return health_.GetCurrent() > 0;
}

bool Robot::IsHostileTo(const Robot& other) const {
    return team_ != other.team_;
}

bool Robot::CanInteract() const {
    return energy_.GetCurrent() >= kInteractionEnergyCost;
}

int Robot::TakeDamage(int amount) {
    int damage_to_health = statuses_.AbsorbDamage(amount);
    return health_.Decrease(damage_to_health);
}

int Robot::Heal(int amount) {
    return health_.Increase(amount);
}

int Robot::InteractWith(Robot& other) {
    if (!CanInteract() || !other.IsAlive() || !IsAlive()) {
        return 0;
    }
    energy_.Decrease(kInteractionEnergyCost);
    if (!IsHostileTo(other)) {
        int healed_amount = other.Heal(attack_);
        return healed_amount;
    }
    int damage_dealt = other.TakeDamage(attack_);
    GainExperience(damage_dealt);
    return damage_dealt;
}

bool Robot::SpendMovementPoints(int cost) {
    if (movement_points_.GetCurrent() < cost) {
        return false;
    }
    movement_points_.Decrease(cost);
    return true;
}

void Robot::BeginTurn() {
    movement_points_.Fill();
}

void Robot::EndTurn() {
    energy_.Increase(kEnergyRegeneration);
    int burn_damage = statuses_.OnTurnEnd();
    if (burn_damage > 0) {
        TakeDamage(burn_damage);
    }
}

void Robot::AddStatus(std::unique_ptr<Status> status) {
    statuses_.Add(std::move(status), *this);
}

bool Robot::CanMove() const {
    return !statuses_.BlocksMovement();
}

const StatusSet& Robot::GetStatuses() const {
    return statuses_;
}

AbilitySet& Robot::GetAbilities() {
    return abilities_;
}

const AbilitySet& Robot::GetAbilities() const {
    return abilities_;
}

bool Robot::SpendEnergy(int amount) {
    if (energy_.GetCurrent() < amount) {
        return false;
    }
    energy_.Decrease(amount);
    return true;
}

bool Robot::TryStartAbility() {
    return !statuses_.InterruptsAbility();
}

void Robot::GainExperience(int amount) {
    experience_.Increase(amount);
    if (experience_.IsFull()) {
        ApplyRankBonuses();
        pending_rank_ups_++;
    }
}

bool Robot::ConsumeRankUp() {
    if (pending_rank_ups_ > 0) {
        pending_rank_ups_--;
        return true;
    }
    return false;
}

void Robot::PrepareForNextLevel() {
    energy_.Fill();
    movement_points_.Fill();
    statuses_.Clear();
}

void Robot::PromoteTo(int target_rank) {
    if (target_rank < rank_) {
        throw std::invalid_argument("Target rank is less than current.");
    } else {
        while (rank_ < target_rank) {
            ApplyRankBonuses();
        }
    }
}

void Robot::ApplyRankBonuses() {
    rank_++;
    experience_.SetMaximum(experience_.GetMaximum() + kExperienceGrowthPerRank);
    experience_.Clear();
    health_.SetMaximum(health_.GetMaximum() + kHealthBonusPerRank);
    health_.Fill();
    energy_.SetMaximum(energy_.GetMaximum() + kEnergyBonusPerRank);
    energy_.Fill();
    attack_ += kAttackBonusPerRank;
}