#ifndef STATISTICS_H
#define STATISTICS_H

#include <cstddef>

struct Statistics
{
    std::size_t totalSensors=0;
    std::size_t activeSensors=0;
    std::size_t inactiveSensors=0;
    double averageMeasurement=0.0;
};

#endif