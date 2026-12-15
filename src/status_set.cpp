#include "status_set.h"

#include <stdexcept>

void StatusSet::Add(std::unique_ptr<Status> status, Robot& target) {
	if (!status) {
		throw std::invalid_argument("Status must not be null.");
	}
	status->OnApply(target);
	bool merged = false;
	for (int i = 0; i < statuses_.Count(); ++i) {
		if (statuses_.Get(i).GetType() == status->GetType()) {
			statuses_.Get(i).Absorb(*status);
			merged = true;
			break;
		}
	}
	if (!merged) {
		statuses_.Add(std::move(status));
	}
	RemoveExpired();
}

bool StatusSet::BlocksMovement() const {
	for (int i = 0; i < statuses_.Count(); ++i) {
		if (statuses_.Get(i).BlocksMovement()) {
			return true;
		}
	}
	return false;
}

bool StatusSet::InterruptsAbility() {
	bool interrupted = false;
	for (int i = 0; i < statuses_.Count(); ++i) {
		if (statuses_.Get(i).InterruptsAbility()) {
			interrupted = true;
		}
	}
	RemoveExpired();
	return interrupted;
}

int StatusSet::AbsorbDamage(int damage) {
	if (damage < 0) {
		throw std::invalid_argument("Damage must not be negative.");
	}
	int remaining = damage;
	for (int i = 0; i < statuses_.Count(); ++i) {
		remaining = statuses_.Get(i).AbsorbDamage(remaining);
	}
	RemoveExpired();
	return remaining;
}

int StatusSet::GetAttackBonus() const {
	int bonus = 0;
	for (int i = 0; i < statuses_.Count(); ++i) {
		bonus += statuses_.Get(i).GetAttackBonus();
	}
	return bonus;
}

int StatusSet::OnTurnEnd() {
	int total = 0;
	for (int i = 0; i < statuses_.Count(); ++i) {
		total += statuses_.Get(i).OnTurnEnd();
	}
	RemoveExpired();
	return total;
}

int StatusSet::Count() const {
	return statuses_.Count();
}

const Status& StatusSet::Get(int index) const {
	return statuses_.Get(index);
}

void StatusSet::Clear() {
	statuses_ = PolymorphicList<Status>();
}

void StatusSet::RemoveExpired() {
	for (int i = statuses_.Count() - 1; i >= 0; --i) {
		if (statuses_.Get(i).IsExpired()) {
			statuses_.Take(i);
		}
	}
}