#ifndef STATICALLOCATION_H
#define STATICALLOCATION_H

#include "IAllocationStrategy.h"

class StaticAllocation : public IAllocationStrategy {
public:
    void allocate(std::vector<User>& users,
                  const std::vector<Resource>& resources) override;

    std::string getName() const override { return "Allocation Statique (Égale)"; }
};

#endif // STATICALLOCATION_H
