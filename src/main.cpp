#include "Benchmark.h"

int main()
{
    Benchmark benchmark;

    benchmark.runInsertionBenchmark();
    benchmark.runSearchBenchmark();
    benchmark.runDeletionBenchmark();
    benchmark.runTraversalBenchmark();
    benchmark.runRangeSearchBenchmark();
    benchmark.runDecoratorBenchmark();

    return 0;
}