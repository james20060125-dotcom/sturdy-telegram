#include "Courier.h"
using namespace std;

Courier::Courier(int id, const string& Gps){
  this->id=id;
  this->Gps=Gps;
  status=CourierStatus::Available;
}
int Courier::getId() const{
  return id;}
string Courier::getGps() const{
  return Gps;}
CourierStatus Courier::getStatus() const{
  return status;}
void Courier::setStatus(CourierStatus newStatus){
  status=newStatus;}

