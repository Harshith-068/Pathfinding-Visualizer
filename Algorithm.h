#ifndef ALGORITHM_H
#define ALGORITHM_H

#include <vector>

#include "Node.h"

class Algorithm
{
public:

    virtual void step() = 0;

    virtual bool isFinished() = 0;

    virtual std::vector<Node*> getPath() = 0;

    virtual int getVisitedCount() = 0;

    virtual ~Algorithm() = default;

};

#endif