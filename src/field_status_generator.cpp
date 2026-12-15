#include "field_status_generator.h"

#include "level_difficulty.h"

FieldStatusGenerator::FieldStatusGenerator(RandomGenerator& random) : random_(random) {}

void FieldStatusGenerator::Generate(Field& field, const std::vector<int>& weights) {
    for (int height = 0; height < field.GetHeight(); ++height) {
        for (int width = 0; width < field.GetWidth(); ++width) {
            Position position{height, width};
            Cell cell = field.GetCell(position);
            if (!cell.IsPassable()) {
                continue;
            }
            int count = random_.NextWeightedIndex(weights);
            while (count > 0) {
                std::vector<StatusType> statuses = {StatusType::kBurning, StatusType::kOverload, StatusType::kShield, StatusType::kSlow};
                StatusType status = statuses[random_.NextIndex(4)];
                bool already_present = false;
                for (StatusType existing_status : cell.GetStatusTypes()) {
                    if (existing_status == status) {
                        already_present = true;
                        break;
                    }
                }
                if (!already_present) {
                    cell.AddStatus(status);
                    --count;
                }
            }
            field.SetCell(position, cell);
        }
    }
}