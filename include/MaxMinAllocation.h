#ifndef MAXMINALLOCATION_H
#define MAXMINALLOCATION_H

#include "IAllocationStrategy.h"

class MaxMinAllocation : public IAllocationStrategy {
public:
    void allocate(std::vector<User>& users,
                  const std::vector<Resource>& resources) override;

    std::string getName() const override { return "Allocation Max-Min Fair"; }
};

#endif // MAXMINALLOCATION_H
