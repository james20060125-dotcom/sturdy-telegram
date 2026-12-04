#include "DispatchEngine.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;

pair<double, double> DispatchEngine::parseLatLon(const string& input, char delimiter) {
    stringstream ss(input);
    string part1;
    string part2;

    if (!getline(ss, part1, delimiter) || !getline(ss, part2, delimiter)) {
        throw invalid_argument("Expected two values separated by delimiter");
    }

    double first = stod(part1);
    double second = stod(part2);
    return {first, second};
}

double DispatchEngine::haversineDistanceMeters(const GpsPoint& a, const GpsPoint& b) {
    const double lat1 = degToRad(a.lat_deg);
    const double lon1 = degToRad(a.lon_deg);
    const double lat2 = degToRad(b.lat_deg);
    const double lon2 = degToRad(b.lon_deg);

    const double dLat = lat2 - lat1;
    const double dLon = lon2 - lon1;

    const double sinHalfLat = sin(dLat / 2.0);
    const double sinHalfLon = sin(dLon / 2.0);

    const double h = sinHalfLat * sinHalfLat +
                     cos(lat1) * cos(lat2) * sinHalfLon * sinHalfLon;

    const double clampedH = min(1.0, max(0.0, h));
    const double centralAngle = 2.0 * asin(sqrt(clampedH));

    return kEarthRadiusMeters * centralAngle;
}

void DispatchEngine::addOrder(const Order& order) {
    Order_info.push_back(order);
}

void DispatchEngine::addCourier(const Courier& courier) {
    Courier_info.push_back(courier);
}

int DispatchEngine::Nearest_courier(int orderId) {
    const Order* targetOrder = nullptr;
    for (const auto& order : Order_info) {
        if (order.getId() == orderId) {
            targetOrder = &order;
            break;
        }
    }

    if (targetOrder == nullptr || Courier_info.empty()) {
        return -1;
    }

    // Replace getPickupGps() and courier.getGps() with your actual getter names
    auto [orderLat, orderLon] = parseLatLon(targetOrder->getPickupGps(), ',');
    GpsPoint pickup{orderLat, orderLon};

    int bestCourierId = -1;
    double bestDistance = numeric_limits<double>::infinity();

    for (const auto& courier : Courier_info) {
        auto [courierLat, courierLon] = parseLatLon(courier.getGps(), ',');
        GpsPoint courierPos{courierLat, courierLon};

        double dist = haversineDistanceMeters(pickup, courierPos);
        if (dist < bestDistance) {
            bestDistance = dist;
            bestCourierId = courier.getId();
        }
    }

    return bestCourierId;
}
