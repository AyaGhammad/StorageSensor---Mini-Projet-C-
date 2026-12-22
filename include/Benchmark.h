#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <vector>
#include <cstddef>

#include "Sensor.h"
#include "StorageFactory.h"

class Benchmark
{
private:
    static constexpr int REPETITIONS = 5;

    std::vector<Sensor> generateSensors(std::size_t count);
    double benchmarkInsertion(
        StorageType type,
        const std::vector<Sensor> &sensors);

    double benchmarkHashInsertion(
        const std::vector<Sensor> &sensors,
        bool useReserve);

    double benchmarkSearch(
        StorageType type,
        const std::vector<Sensor> &sensors,
        const std::vector<int> &searchIds);

    std::vector<int> generateSearchIds(
        std::size_t count,
        std::size_t maxId);
    double benchmarkDeletion(
        StorageType type,
        const std::vector<Sensor> &sensors,
        const std::vector<int> &deletionIds);

    std::vector<int> generateDeletionIds(
        std::size_t count,
        std::size_t maxId);
    double benchmarkTraversal(
        StorageType type,
        const std::vector<Sensor> &sensors);
        double benchmarkRangeSearch(
    StorageType type,
    const std::vector<Sensor>& sensors,
    int minId,
    int maxId
);
double benchmarkDecoratorOverhead(
    StorageType type,
    const std::vector<Sensor>& sensors,
    const std::vector<int>& searchIds,
    bool useDecorator
);

public:
    void runInsertionBenchmark();
    void runSearchBenchmark();
    void runDeletionBenchmark();
    void runTraversalBenchmark();
    void runRangeSearchBenchmark();
    void runDecoratorBenchmark();
};

#endif
