// 1. HEADER GUARD (Top of file)
#ifndef ORDER_H
#define ORDER_H

// 2. INCLUDES (Only libraries used in the declarations below)
#include <string>
using namespace std;
// 3. ENUMS / CONSTANTS (Optional: fixed states or categories)


// 4. CLASS DECLARATION (Ends with a semicolon!)
class Order {
private:
    
    int id;
    string pickupGps;
   
   
public:
    // Constructor: Same name as class, no return type
    Order(int id, const string& pickupGps);

    // Getters: <return_type> <name>() const; 
    int getId() const; //to read the datas in the order without changing it
    string getPickupGps() const;};
    
    
 

  
#endif
