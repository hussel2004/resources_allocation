#ifndef DYNAMICALLOCATION_H
#define DYNAMICALLOCATION_H

#include "IAllocationStrategy.h"

class DynamicAllocation : public IAllocationStrategy {
public:
    void allocate(std::vector<User>& users,
                  const std::vector<Resource>& resources) override;

    std::string getName() const override { return "Allocation Dynamique (Demande)"; }
};

#endif // DYNAMICALLOCATION_H
