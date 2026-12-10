#pragma once

#include "AdvertiserCatalog.hpp"
#include "Statistics.hpp"

#include <string>

class ConsoleView {
public:
    void showMenu() const;
    void showAdvertiserCatalog(const AdvertiserCatalog& catalog) const;
    void showAd(
        const Advertiser& advertiser,
        const std::string& message,
        int displaySeconds
    ) const;
    void showStatistics(
        const AdvertiserCatalog& catalog,
        const Statistics& stats
    ) const;
    void showError(const std::string& message) const;
};