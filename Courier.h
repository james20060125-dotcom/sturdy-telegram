#ifndef COURIER_H
#define COURIER_H

#include <string>
using namespace std;

class Courier{
private:
  int id;
  string  Gps;


public:
  Courier(int id, const string& Gps);

  int getId() const;
  string getGps() const;
};

#endif



  

