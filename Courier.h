#ifndef COURIER_H
#define COURIER_H

#include <string>
using namespace std;
enum class CourierStatus {
  Available,
  Assigned,
  Delivering,
  Offline
};

class Courier{
private:
  int id;
  string  Gps;
  CourierStatus status;

public:
  Courier(int id, const string& Gps);

  int getId() const;
  string getGps() const;
  CourierStatus getStatus() const;

  void setStatus(CourierStatus newStatus);
};

#endif



  

