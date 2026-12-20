#include "StorageFactory.h"
#include "MapStorage.h"
#include "HashStorage.h"

#include <stdexcept>

std::unique_ptr<IStorage> StorageFactory::create(StorageType type)
{
    switch (type)
    {
        case StorageType::Map:
            return std::make_unique<MapStorage>();

        case StorageType::Hash:
            return std::make_unique<HashStorage>();

        default:
            throw std::invalid_argument("Type de stockage inconnu");
    }
}
