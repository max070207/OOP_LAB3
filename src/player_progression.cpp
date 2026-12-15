#include "player_progression.h"

#include "command_source.h"
#include "game_view.h"

PlayerProgression::PlayerProgression(CommandSource& input, GameView& view) : input_(input), view_(view) {}

void PlayerProgression::ChooseStartingAbility(Robot& player) {
    std::vector<std::string> ability_names = {"Area Strike", "Ranged Strike", "Heal", "Teleport"};
    view_.ShowMenu("Choose your starting ability:", ability_names);
    int choice = input_.ReadChoice(static_cast<int>(ability_names.size()));
    std::vector<AbilityType> types = {AbilityType::kAreaStrike, AbilityType::kRangedStrike, AbilityType::kHeal, AbilityType::kTeleport};
    player.GetAbilities().Add(ability_factory_.Create(types[choice]));
}

void PlayerProgression::ResolveRankUps(Robot& player) {
    while (player.ConsumeRankUp()) {
        const std::vector<AbilityType> all_abilities = {AbilityType::kAreaStrike, AbilityType::kRangedStrike, AbilityType::kHeal, AbilityType::kTeleport};
        std::vector<std::string> options;
        std::vector<AbilityType> learn_types;
        std::vector<AbilityType> upgrade_types;
        for (AbilityType ability : all_abilities) {
            if (player.GetAbilities().Has(ability)) {
                continue;
            } else {
                learn_types.push_back(ability);
                options.push_back("Learn " + std::string(ability_factory_.Create(ability)->GetName()));
            }
        }
        for (int i = 0; i < player.GetAbilities().Count(); ++i) {
            Ability& ability = player.GetAbilities().Get(i);
            if (ability.CanUpgrade()) {
                upgrade_types.push_back(ability.GetType());
                options.push_back("Upgrade " + ability.GetName() + ": " + ability.GetUpgradeDescription());
            }
        }
        view_.ShowMenu("Choose an ability:", options);
        const int choice = input_.ReadChoice(static_cast<int>(options.size()));
        if (choice < static_cast<int>(learn_types.size())) {
            player.GetAbilities().Add(ability_factory_.Create(learn_types[choice]));
        } else {
            const int upgrade_choice = choice - static_cast<int>(learn_types.size());
            if (upgrade_choice >= 0 && upgrade_choice < static_cast<int>(upgrade_types.size())) {
                const AbilityType upgrade_type = upgrade_types[upgrade_choice];
                for (int i = 0; i < player.GetAbilities().Count(); ++i) {
                    Ability& ability = player.GetAbilities().Get(i);
                    if (ability.GetType() == upgrade_type) {
                        ability.Upgrade();
                        break;
                    }
                }
            }
        }
    }
}