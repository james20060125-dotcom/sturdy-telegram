#ifndef DISPATCHENGINE_H
#define DISPATCHENGINE_H

#include <cmath>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "Courier.h"
#include "Order.h"

struct GpsPoint {
    double latDeg;
    double lonDeg;
};

constexpr double kEarthRadius = 6371008.8;
constexpr double kPi = 3.14159265358979323846;

constexpr double degToRad(double deg) {
    return deg * (kPi / 180.0);
}

class DispatchEngine {
private:
    std::vector<std::unique_ptr<Order>> orders;
    std::vector<Courier> couriers;

    std::pair<double, double> parseLatLon(const std::string& s);
    double distanceMeters(const GpsPoint& a, const GpsPoint& b);

public:
    void addOrder(const Order& order);
    void addCourier(const Courier& courier);
    int nearestCourier(int orderId); // returns courier id, or -1 if none

    const std::vector<std::unique_ptr<Order>>& getOrders() const;
    const std::vector<Courier>& getCouriers() const;
};

#endif
