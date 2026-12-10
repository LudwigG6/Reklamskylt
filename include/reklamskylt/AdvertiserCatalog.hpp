#pragma once

#include "Advertiser.hpp"

#include <cstddef>
#include <vector>

class AdvertiserCatalog {
public:
    void addAdvertiser(const Advertiser& advertiser);
    const std::vector<Advertiser>& getAll() const noexcept;
    std::size_t size() const noexcept;

private:
    std::vector<Advertiser> advertisers;
};