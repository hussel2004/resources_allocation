#ifndef WEIGHTEDFAIRALLOCATION_H
#define WEIGHTEDFAIRALLOCATION_H

#include "IAllocationStrategy.h"

class WeightedFairAllocation : public IAllocationStrategy {
public:
    void allocate(std::vector<User>& users,
                  const std::vector<Resource>& resources) override;

    std::string getName() const override { return "Allocation Pondérée (Weighted Fair)"; }
};

#endif // WEIGHTEDFAIRALLOCATION_H
