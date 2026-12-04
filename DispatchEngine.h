#ifndef DISPATCHENGINE_H
#define DISPATCHENGINE_H

#include <string>
#include <vector>
#include "Courier.h"
#include "Order.h"
struct GpsPoint {
    double lat_deg;
    double lon_deg;
};

constexpr double kEarthRadiusMeters = 6371008.8;
constexpr double kPi = 3.14159265358979323846;

constexpr double degToRad(double deg) {
    return deg * (kPi / 180.0);
}
class DispatchEngine {
private:
    std::vector<Order> Order_info;
    std::vector<Courier> Courier_info;

    std::pair<double, double> parseLatLon(const std::string& input, char delimiter = ',');
    double haversineDistanceMeters(const GpsPoint& a, const GpsPoint& b);

public:
    void addOrder(const Order& order);
    void addCourier(const Courier& courier);
    int Nearest_courier(int orderId);
};
#endif
  
