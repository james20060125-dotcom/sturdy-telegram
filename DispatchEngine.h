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
  void addOrder(const Order& order);
  void addCourier(const Courier& courier);
  int Nearest_courier(int orderId);
};
#endif
  
  
