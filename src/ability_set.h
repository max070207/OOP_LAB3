#pragma once

#include "polymorphic_list.h"
#include "ability.h"

#include <memory>
#include <vector>

class AbilitySet {
public:
	void Add(std::unique_ptr<Ability> ability);
	bool Has(AbilityType type) const;
	int Count() const;
	Ability& Get(int index);
	const Ability& Get(int index) const;
	int IndexOf(AbilityType ability_type) const;

private:
	PolymorphicList<Ability> abilities_;
};