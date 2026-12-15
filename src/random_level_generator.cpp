#include "position.h"
#include "random_level_generator.h"
#include "random_generator.h"

#include <stdexcept>
#include <algorithm>
#include <queue>
#include <vector>

#include "direction.h"

const int kBaseWidth = 20;
const int kWidthGrown = 2;
const int kMaxWidth = 50;
const int kBaseHeight = 10;
const int kHeightGrown = 1;
const int kMaxHeight = 30;
const int kHeavyTerrainPercent = 8;
const int kCellsPerWallSegment = 60;
const int kMinSegmentLength = 2;
const int kMaxSegmentLength = 5;
const int kBaseEnemyCount = 2;
const int kMaxEnemyCount = 12;
const int kMinEnemyDistance = 5;
const int kMinFactoryDistance = 6;
const int kFactoryFirstLevel = 3;
const int kRankGrowthPerLevel = 2;
const int kBaseEmptyWeight = 80;
const int kEmptyWeightStep = 10;
const int kMinEmptyWeight = 30;
const int kMaxAttempts = 100;

RandomLevelGenerator::RandomLevelGenerator(RandomGenerator& random) : random_(random) {}

LevelDifficulty RandomLevelGenerator::GetDifficulty(int level_number) const {
    if (level_number < 1) {
        throw std::invalid_argument("Level number must be greater than 0.");
    }
    int enemy_rank = 1 + kRankGrowthPerLevel * (level_number - 1);
    int empty_weight = std::max(kMinEmptyWeight, kBaseEmptyWeight - kEmptyWeightStep * (level_number - 1));
    int rest = 100 - empty_weight;
    int one_status_weight = rest * 3 / 4;
    int two_status_weight = rest - one_status_weight;
    return LevelDifficulty(enemy_rank, {empty_weight, one_status_weight, two_status_weight});
}

LevelDescription RandomLevelGenerator::Generate(int level_number) {
    LevelDifficulty difficulty = GetDifficulty(level_number);
    int width = std::min(kBaseWidth + kWidthGrown * (level_number - 1), kMaxWidth);
    int height = std::min(kBaseHeight + kHeightGrown * (level_number - 1), kMaxHeight);
    int enemy_count = std::min(kBaseEnemyCount + level_number, kMaxEnemyCount);
    for (int attempt = 0; attempt < kMaxAttempts; ++attempt) {
        std::vector<std::string> grid = BuildGrid(width, height);
        std::vector<Position> free_cells = FindCells(grid, '.');
        if (free_cells.empty()) {
            continue;
        }
        Position start = TakeRandom(free_cells);
        RemoveUnreachable(grid, start);
        grid[start.GetRow()][start.GetColumn()] = '@';
        std::vector<Position> candidates;
        for (const Position& cell : FindCells(grid, '.')) {
            if (cell.DistanceTo(start) >= kMinEnemyDistance) {
                candidates.push_back(cell);
            }
        }
        if (static_cast<int>(candidates.size()) < enemy_count + 1) {
            continue;
        }
        for (int i = 0; i < enemy_count; ++i) {
            Position enemy = TakeRandom(candidates);
            grid[enemy.GetRow()][enemy.GetColumn()] = 'E';
        }
        Position ally = TakeRandom(candidates);
        grid[ally.GetRow()][ally.GetColumn()] = 'A';
        if (level_number >= kFactoryFirstLevel && !TryPlaceFactory(grid, start)) {
            continue;
        }
        return LevelDescription(grid, difficulty);
    }
    throw std::runtime_error("Could not generate a valid level.");
}

bool RandomLevelGenerator::IsPassable(char symbol) const {
    return symbol == '.' || symbol == '=' || symbol == '@' || symbol == 'E' || symbol == 'A';
}

std::vector<Position> RandomLevelGenerator::FindCells(const std::vector<std::string>& grid, char symbol) const {
    std::vector<Position> cells;
    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        for (int column = 0; column < static_cast<int>(grid[row].size()); ++column) {
            if (grid[row][column] == symbol) {
                cells.push_back(Position{row, column});
            }
        }
    }
    return cells;
}

Position RandomLevelGenerator::TakeRandom(std::vector<Position>& cells) {
    int index = random_.NextInt(0, static_cast<int>(cells.size()) - 1);
    Position chosen = cells[index];
    cells[index] = cells.back();
    cells.pop_back();
    return chosen;
}

std::vector<std::vector<bool>> RandomLevelGenerator::MarkReachable(const std::vector<std::string>& grid, Position start) const {
    int height = static_cast<int>(grid.size());
    int width = static_cast<int>(grid[0].size());
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    std::queue<Position> waiting;
    waiting.push(start);
    visited[start.GetRow()][start.GetColumn()] = true;
    const Direction directions[] = {Direction::kUp, Direction::kDown, Direction::kLeft, Direction::kRight};
    while (!waiting.empty()) {
        Position current = waiting.front();
        waiting.pop();
        for (Direction direction : directions) {
            Position next = current.Moved(direction);
            int row = next.GetRow();
            int column = next.GetColumn();
            if (row < 0 || row >= height || column < 0 || column >= width) {
                continue;
            }
            if (visited[row][column] || !IsPassable(grid[row][column])) {
                continue;
            }
            visited[row][column] = true;
            waiting.push(next);
        }
    }
    return visited;
}

int RandomLevelGenerator::CountReachable(const std::vector<std::string>& grid, Position start) const {
	std::vector<std::vector<bool>> visited = MarkReachable(grid, start);
	int reached = 0;
	for (const std::vector<bool>& row : visited) {
		for (bool cell : row) {
			if (cell) {
                ++reached;
            }
		}
	}
	return reached;
}

void RandomLevelGenerator::RemoveUnreachable(std::vector<std::string>& grid, Position start) const {
	std::vector<std::vector<bool>> visited = MarkReachable(grid, start);
	for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
		for (int column = 0; column < static_cast<int>(grid[row].size()); ++column) {
			if (!visited[row][column] && IsPassable(grid[row][column])) {
				grid[row][column] = '#';
			}
		}
	}
}

int RandomLevelGenerator::CountPassable(const std::vector<std::string>& grid) const {
    int count = 0;
    for (const std::string& row : grid) {
        for (char symbol : row) {
            if (IsPassable(symbol)) {
                ++count;
            }
        }
    }
    return count;
}

std::vector<std::string> RandomLevelGenerator::BuildGrid(int width, int height) {
    std::vector<std::string> grid(height, std::string(width, '.'));
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            bool on_border = row == 0 || column == 0 || row == height - 1 || column == width - 1;
            if (on_border) {
                grid[row][column] = '#';
            } else if (random_.NextInt(1, 100) <= kHeavyTerrainPercent) {
                grid[row][column] = '=';
            }
        }
    }
    int segments = width * height / kCellsPerWallSegment;
    for (int segment = 0; segment < segments; ++segment) {
        bool horizontal = random_.NextIndex(2) == 0;
        int length = random_.NextInt(kMinSegmentLength, kMaxSegmentLength);
        int row = random_.NextInt(1, height - 2);
        int column = random_.NextInt(1, width - 2);
        for (int step = 0; step < length; ++step) {
            int r = horizontal ? row : row + step;
            int c = horizontal ? column + step : column;
            if (r >= 1 && r <= height - 2 && c >= 1 && c <= width - 2) {
                grid[r][c] = '#';
            }
        }
    }
    return grid;
}

bool RandomLevelGenerator::TryPlaceFactory(std::vector<std::string>& grid, Position start) {
    int height = static_cast<int>(grid.size());
    int width = static_cast<int>(grid[0].size());
    std::vector<Position> candidates;
    for (int row = 1; row + 1 < height - 1; ++row) {
        for (int column = 1; column + 1 < width - 1; ++column) {
            bool fits = grid[row][column] == '.' && grid[row][column + 1] == '.' && grid[row + 1][column] == '.' && grid[row + 1][column + 1] == '.';
            Position top_left{row, column};
            if (fits && top_left.DistanceTo(start) >= kMinFactoryDistance) {
                candidates.push_back(top_left);
            }
        }
    }
    while (!candidates.empty()) {
        Position top_left = TakeRandom(candidates);
        int passable_before = CountPassable(grid);
        int row = top_left.GetRow();
        int column = top_left.GetColumn();
        for (int dr = 0; dr <= 1; ++dr) {
            for (int dc = 0; dc <= 1; ++dc) {
                grid[row + dr][column + dc] = 'F';
            }
        }
        if (CountReachable(grid, start) == passable_before - 4) {
            return true;
        }
        for (int dr = 0; dr <= 1; ++dr) {
            for (int dc = 0; dc <= 1; ++dc) {
                grid[row + dr][column + dc] = '.';
            }
        }
    }
    return false;
}