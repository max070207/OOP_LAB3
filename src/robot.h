#pragma once

#include <memory>
#include <vector>

#include "team.h"
#include "bounded_value.h"
#include "status_set.h"
#include "ability_set.h"


class BoundedValueState {
public:
    int maximum;
    int current;
};

class AbilityState {
public:
    AbilityType type;
    std::vector<int> parameters;
};

class StatusState {
public:
    StatusType type;
    std::vector<int> parameters;
};

class RobotState {
public:
    Team team;
    BoundedValueState health;
    BoundedValueState energy;
    BoundedValueState experience;
    BoundedValueState movement_points;
    int attack;
    int vision_radius;
    int rank;
    int pending_rank_ups;
    std::vector<AbilityState> abilities;
    std::vector<StatusState> statuses;
};

class Robot {
public:
    Robot(Team team, int max_health, int attack, int max_energy, int speed, int vision_radius, int experience_to_rank_up);
    explicit Robot(const RobotState& state);

    Team GetTeam() const;
    const BoundedValue& GetHealth() const;
    const BoundedValue& GetEnergy() const;
    const BoundedValue& GetExperience() const;
    const BoundedValue& GetMovementPoints() const;
    int GetAttack() const;
    int GetVisionRadius() const;
    int GetRank() const;
    int GetPendingRankUps() const;
    RobotState GetState() const;

    bool IsAlive() const;
    bool IsHostileTo(const Robot& other) const;
    bool CanInteract() const;
    int TakeDamage(int amount);
    int Heal(int amount);
    void BeginTurn();
    void EndTurn();
    int InteractWith(Robot& other);
    bool SpendMovementPoints(int amount);
    void AddStatus(std::unique_ptr<Status> status);
    bool CanMove() const;
    const StatusSet& GetStatuses() const;
    AbilitySet& GetAbilities();
    const AbilitySet& GetAbilities() const;
    bool SpendEnergy(int amount);
    bool TryStartAbility();
    void GainExperience(int amount);
    bool ConsumeRankUp();
    void PrepareForNextLevel();
    void PromoteTo(int target_rank);

private:
    Team team_;
    BoundedValue health_;
    BoundedValue energy_;
    BoundedValue experience_;
    BoundedValue movement_points_;
    int attack_;
    int vision_radius_;
    int rank_;
    StatusSet statuses_;
    AbilitySet abilities_;
    int pending_rank_ups_;

    void ApplyRankBonuses();
};