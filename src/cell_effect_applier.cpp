#include "cell_effect_applier.h"
#include "robot.h"

CellEffectApplier::CellEffectApplier(RandomGenerator& random, StatusFactory status_factory) : random_(random), status_factory_(status_factory) {}

void CellEffectApplier::Apply(Field& field, Position position, Robot& robot) {
    Cell current_cell = field.GetCell(position);
    if (current_cell.GetStatusTypes().empty()) {
        return;
    }
    for (StatusType status : current_cell.GetStatusTypes()) {
        robot.AddStatus(status_factory_.Create(status));
    }
    int random_status_type = random_.NextIndex(static_cast<int>(current_cell.GetStatusTypes().size()));
    current_cell.RemoveStatusAt(random_status_type);
    field.SetCell(position, current_cell);
}