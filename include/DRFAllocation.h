#ifndef DRFALLOCATION_H
#define DRFALLOCATION_H

#include "IAllocationStrategy.h"

class DRFAllocation : public IAllocationStrategy {
public:
    void allocate(std::vector<User>& users,
                  const std::vector<Resource>& resources) override;

    std::string getName() const override { return "Dominant Resource Fairness (DRF)"; }
};

#endif // DRFALLOCATION_H
