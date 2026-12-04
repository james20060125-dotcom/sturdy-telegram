#include "DispatchEngine.h"

#include <stdexcept>

std::pair<double, double> DispatchEngine::parseLatLon(const std::string& s) {
    size_t comma = s.find(',');
    if (comma == std::string::npos) {
        throw std::invalid_argument("missing comma in gps");
    }

    size_t latEnd = 0;
    size_t lonEnd = 0;
    std::string latStr = s.substr(0, comma);
    std::string lonStr = s.substr(comma + 1);

    double lat = std::stod(latStr, &latEnd);
    double lon = std::stod(lonStr, &lonEnd);

    if (latEnd == 0 || lonEnd == 0 || !std::isfinite(lat) || !std::isfinite(lon)) {
        throw std::invalid_argument("bad gps number");
    }
    if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0) {
        throw std::out_of_range("gps out of range");
    }
    return {lat, lon};
}

double DispatchEngine::distanceMeters(const GpsPoint& a, const GpsPoint& b) {
    double lat1 = degToRad(a.latDeg);
    double lon1 = degToRad(a.lonDeg);
    double lat2 = degToRad(b.latDeg);
    double lon2 = degToRad(b.lonDeg);

    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    double sLat = std::sin(dLat / 2.0);
    double sLon = std::sin(dLon / 2.0);
    double h = sLat * sLat + std::cos(lat1) * std::cos(lat2) * sLon * sLon;
    if (h < 0.0) h = 0.0;
    if (h > 1.0) h = 1.0;

    return 2.0 * kEarthRadius * std::atan2(std::sqrt(h), std::sqrt(1.0 - h));
}

void DispatchEngine::addOrder(const Order& order) {
    orders.push_back(std::make_unique<Order>(order));
}

void DispatchEngine::addCourier(const Courier& courier) {
    couriers.push_back(courier);
}

int DispatchEngine::nearestCourier(int orderId) {
    const Order* targetOrder = nullptr;
    for (const auto& o : orders) {
        if (o && o->getId() == orderId) {
            targetOrder = o.get();
            break;
        }
    }
    if (!targetOrder) return -1;

    auto [oLat, oLon] = parseLatLon(targetOrder->getPickupGps());
    GpsPoint orderPos{oLat, oLon};

    double bestDist = -1.0;
    int bestId = -1;

    for (const auto& c : couriers) {
        auto [cLat, cLon] = parseLatLon(c.getGps());
        double d = distanceMeters(orderPos, GpsPoint{cLat, cLon});
        if (bestDist < 0.0 || d < bestDist) {
            bestDist = d;
            bestId = c.getId();
        }
    }

    return bestId;
}

const std::vector<std::unique_ptr<Order>>& DispatchEngine::getOrders() const {
    return orders;
}

const std::vector<Courier>& DispatchEngine::getCouriers() const {
    return couriers;
}
