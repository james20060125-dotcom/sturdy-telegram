#ifndef DISPATCH_H
#define DISPATCH_H

#include <string>
#include <vector>
#include "Courier.h"
#include "Order.h"

class Dispatch{
private:
  std::vector<Order> Order_info;
  std::vector<Courier> Courier_info;

public:
  int Nearest_courier(const std::string& Gps, const std::string& pickupgps);
};
#endif
  
  
