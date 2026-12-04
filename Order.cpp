#include "Order.h"
using namespace std;

Order::Order(int id, const string& pickupGps) {
  this->id = id;//prevent the naming clash
  this->pickupGps = pickupGps;

}
int Order::getId() const{
  return this->id;}
string Order::getPickupGps() const{
  return this->pickupGps;}
