// 1. HEADER GUARD (Top of file)
#ifndef ORDER_H
#define ORDER_H

// 2. INCLUDES (Only libraries used in the declarations below)
#include <string>
using namespace std;
// 3. ENUMS / CONSTANTS (Optional: fixed states or categories)
enum class OrderStatus {
    Pending,
    Assigned,
    Picked_up,
    Delivered
    
};

// 4. CLASS DECLARATION (Ends with a semicolon!)
class Order {
private:
    // Member variables: <type> <name>;
    int id;
    string pickupGps;
    string dropoffGps;
    OrderStatus status;

public:
    // Constructor: Same name as class, no return type
    Order(int id, const string& pickupGps, const string& dropoffGps);

    // Getters: <return_type> <name>() const; 
    int getId() const; //to read the datas in the order without changing it
    string getPickupGps() const;
    string getDropoffGps() const;
    OrderStatus getOrderStatus() const;
 
    // Setters / Actions: <return_type> <name>(<parameters>);
    void setStatus(OrderStatus newStatus);
}; // <--- DO NOT FORGET THIS SEMICOLON

// 5. END HEADER GUARD (Bottom of file)
#endif
