#include "DispatchEngine.h"
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;
struct GpsPoint {
    double lat_deg;
    double lon_deg;
};

constexpr double kEarthRadiusMeters = 6371008.8; // Mean Earth radius (IUGG)
constexpr double kPi = 3.14159265358979323846;

constexpr double degToRad(double deg) {
    return deg * (kPi / 180.0);
}

double calculateDistance(const GpsPoint& a, const GpsPoint& b) {
    const double lat1 = degToRad(a.lat_deg);
    const double lon1 = degToRad(a.lon_deg);
    const double lat2 = degToRad(b.lat_deg);
    const double lon2 = degToRad(b.lon_deg);

    const double dLat = lat2 - lat1;
    const double dLon = lon2 - lon1;

    const double sinHalfLat = std::sin(dLat / 2.0);
    const double sinHalfLon = std::sin(dLon / 2.0);

    const double h = sinHalfLat * sinHalfLat +
                     std::cos(lat1) * std::cos(lat2) * sinHalfLon * sinHalfLon;

    // Clamp to [0.0, 1.0] to guard against floating-point rounding past 1.0
    const double clampedH = std::min(1.0, std::max(0.0, h));
    const double centralAngle = 2.0 * std::asin(std::sqrt(clampedH));

    return kEarthRadiusMeters * centralAngle;
}
  
int Dispatch::Nearest_courier(int orderId) {
    // 1. Find the order's pickup GPS from Order_info
    std::string targetPickupGps = "";
    for (const auto& order : Order_info) {
        if (order.getId() == orderId) {
            targetPickupGps = order.getPickupGps();
            break;
        }
    }
    if (targetPickupGps.empty()) return -1; // Order not found

    // 2. Compare against every courier's own GPS in Courier_info
    int bestCourierId = -1;
    double minDistance = 1e9; // Large initial value

    for (const auto& courier : Courier_info) {
        if (!getStatus():Courier) continue;

        double dist = calculateDistance(courier.getGps(), targetPickupGps);
        if (dist < minDistance) {
            minDistance = dist;
            bestCourierId = courier.getId();
        }
    }

    return bestCourierId;
}
