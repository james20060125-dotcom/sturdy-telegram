#include "Order.h"
using namespace std;

Order::Order(int id, const string& pickupGps, const string& dropoffGps) {
  this->id = id;//prevent the naming clash
  this->pickupGps = pickupGps;
  this->dropoffGps = dropoffGps;
  status = OrderStatus::Pending;
}
int Order::getId() const{
  return this->id;}
string Order::getPickupGps() const{
  return this->pickupGps;}
string Order::getDropoffGps() const{
  return this-> dropoffGps;}
OrderStatus Order::getOrderStatus() const{
  return status;}
void Order::setStatus(OrderStatus newstatus){
  status=newstatus;}

