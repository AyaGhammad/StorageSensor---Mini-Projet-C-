
#include "StorageDecorator.h"

#include <stdexcept>
#include <utility>

// ================================
// ScopedMeasurement
// ================================

StorageDecorator::ScopedMeasurement::ScopedMeasurement(
    StorageMetrics &metrics)
    : metrics(metrics),
      start(std::chrono::steady_clock::now())
{
}

StorageDecorator::ScopedMeasurement::~ScopedMeasurement()
{
    auto end = std::chrono::steady_clock::now();

    auto duration =
        std::chrono::duration_cast<std::chrono::nanoseconds>(
            end - start)
            .count();

    metrics.totalCalls++;
    metrics.totalDurationNs +=
        static_cast<std::uint64_t>(duration);
}

// ================================
// Constructeur
// ================================

StorageDecorator::StorageDecorator(
    std::unique_ptr<IStorage> storage)
    : storage(std::move(storage))
{
    if (!this->storage)
    {
        throw std::invalid_argument(
            "Le stockage a decorer ne peut pas etre null.");
    }
}

// ================================
// Operations de modification
// ================================

bool StorageDecorator::add(const Sensor &sensor)
{
    metrics.addCalls++;
    ScopedMeasurement timer(metrics);

    return storage->add(sensor);
}

Sensor *StorageDecorator::find(int id)
{
    metrics.findCalls++;
    ScopedMeasurement timer(metrics);

    return storage->find(id);
}

bool StorageDecorator::modify(
    int id,
    const Sensor &updatedSensor)
{
    metrics.modifyCalls++;
    ScopedMeasurement timer(metrics);

    return storage->modify(id, updatedSensor);
}

bool StorageDecorator::remove(int id)
{
    metrics.removeCalls++;
    ScopedMeasurement timer(metrics);

    return storage->remove(id);
}

// ================================
// Operations de consultation
// ================================

std::vector<Sensor> StorageDecorator::getAll() const
{
    metrics.getAllCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getAll();
}

std::vector<Sensor> StorageDecorator::getAllOrdered() const
{
    metrics.getAllOrderedCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getAllOrdered();
}

std::vector<Sensor> StorageDecorator::getByRange(
    int minId,
    int maxId) const
{
    metrics.getByRangeCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getByRange(minId, maxId);
}

std::vector<Sensor> StorageDecorator::getByType(
    const std::string &type) const
{
    metrics.getByTypeCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getByType(type);
}

std::vector<Sensor> StorageDecorator::getByStatus(
    bool active) const
{
    metrics.getByStatusCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getByStatus(active);
}

std::vector<Sensor> StorageDecorator::getByLocation(
    const std::string &location) const
{
    metrics.getByLocationCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getByLocation(location);
}

Statistics StorageDecorator::getStatistics() const
{
    metrics.getStatisticsCalls++;
    ScopedMeasurement timer(metrics);

    return storage->getStatistics();
}

// ================================
// Reinitialisation
// ================================

void StorageDecorator::clear()
{
    metrics.clearCalls++;
    ScopedMeasurement timer(metrics);

    storage->clear();
}

// ================================
// Consultation des mesures
// ================================

const StorageMetrics &StorageDecorator::getMetrics() const
{
    return metrics;
}
