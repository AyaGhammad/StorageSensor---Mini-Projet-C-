
#ifndef STORAGE_DECORATOR_H
#define STORAGE_DECORATOR_H

#include "IStorage.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>

struct StorageMetrics
{
    std::size_t totalCalls = 0;
    std::uint64_t totalDurationNs = 0;

    std::size_t addCalls = 0;
    std::size_t findCalls = 0;
    std::size_t modifyCalls = 0;
    std::size_t removeCalls = 0;
    std::size_t getAllCalls = 0;
    std::size_t getAllOrderedCalls = 0;
    std::size_t getByRangeCalls = 0;
    std::size_t getByTypeCalls = 0;
    std::size_t getByStatusCalls = 0;
    std::size_t getByLocationCalls = 0;
    std::size_t getStatisticsCalls = 0;
    std::size_t clearCalls = 0;
};

class StorageDecorator : public IStorage
{
private:
    std::unique_ptr<IStorage> storage;
    mutable StorageMetrics metrics;

    class ScopedMeasurement
    {
    private:
        StorageMetrics& metrics;
        std::chrono::steady_clock::time_point start;

    public:
        explicit ScopedMeasurement(StorageMetrics& metrics);

        ~ScopedMeasurement();
    };

public:
    explicit StorageDecorator(std::unique_ptr<IStorage> storage);

    bool add(const Sensor& sensor) override;
    Sensor* find(int id) override;
    bool modify(int id, const Sensor& updatedSensor) override;
    bool remove(int id) override;

    std::vector<Sensor> getAll() const override;
    std::vector<Sensor> getAllOrdered() const override;
    std::vector<Sensor> getByRange(int minId, int maxId) const override;
    std::vector<Sensor> getByType(const std::string& type) const override;
    std::vector<Sensor> getByStatus(bool active) const override;
    std::vector<Sensor> getByLocation(const std::string& location) const override;

    Statistics getStatistics() const override;

    void clear() override;

    const StorageMetrics& getMetrics() const;
};

#endif
