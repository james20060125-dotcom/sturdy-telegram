#include "Courier.h"
using namespace std;

Courier::Courier(int id, const string& Gps){
  this->id=id;
  this->Gps=Gps;
  
}
int Courier::getId() const{
  return id;}
string Courier::getGps() const{
  return Gps;}


