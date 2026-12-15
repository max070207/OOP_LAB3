#pragma once

#include <memory>

#include "status.h"

class StatusFactory {
public:
    std::unique_ptr<Status> Create(StatusType type) const;
};