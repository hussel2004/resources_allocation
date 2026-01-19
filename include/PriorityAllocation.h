#ifndef PRIORITYALLOCATION_H
#define PRIORITYALLOCATION_H

#include "IAllocationStrategy.h"

class PriorityAllocation : public IAllocationStrategy {
public:
    void allocate(std::vector<User>& users,
                  const std::vector<Resource>& resources) override;

    std::string getName() const override { return "Allocation Priorité-Basée"; }
};

#endif // PRIORITYALLOCATION_H
