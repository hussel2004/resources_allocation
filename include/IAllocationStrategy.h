#ifndef IALLOCATIONSTRATEGY_H
#define IALLOCATIONSTRATEGY_H

#include "ResourceModel.h"
#include <vector>
#include <string>

class IAllocationStrategy {
public:
    virtual ~IAllocationStrategy() = default;

    // Le contrat que toutes les stratégies doivent implémenter
    virtual void allocate(std::vector<User>& users,
                          const std::vector<Resource>& resources) = 0;

    virtual std::string getName() const = 0;
};

#endif // IALLOCATIONSTRATEGY_H
