#include "ability_factory.h"
#include "area_strike.h"
#include "ranged_strike.h"
#include "heal.h"
#include "teleport.h"
#include <stdexcept>

const int kAreaStrikeDamage = 15;
const int kAreaStrikeRadius = 1;
const int kAreaStrikeEnergy = 20;
const int kRangedStrikeDamage = 25;
const int kRangedStrikeRange = 3;
const int kRangedStrikeEnergy = 25;
const int kHealAmount = 30;
const int kHealEnergy = 15;
const int kTeleportRadius = 5;
const int kTeleportEnergy = 20;

std::unique_ptr<Ability> AbilityFactory::Create(AbilityType type) const {
	switch (type) {
	case AbilityType::kAreaStrike:
		return std::make_unique<AreaStrike>(kAreaStrikeDamage, kAreaStrikeRadius, kAreaStrikeEnergy);
	case AbilityType::kRangedStrike:
		return std::make_unique<RangedStrike>(kRangedStrikeDamage, kRangedStrikeRange, kRangedStrikeEnergy);
	case AbilityType::kHeal:
		return std::make_unique<Heal>(kHealAmount, kHealEnergy);
	case AbilityType::kTeleport:
		return std::make_unique<Teleport>(kTeleportRadius, kTeleportEnergy);
	}
	throw std::logic_error("Unknown ability type");
}