#include "Courier.h"
#include "DispatchEngine.h"
#include "Order.h"

#include <exception>
#include <iostream>
#include <string>

using namespace std;

int main() {
    DispatchEngine engine;

    try {
        // Sample orders and couriers using "lat, lon" strings
        Order order1(101, "22.2849, 114.1589", "22.3020, 114.1740");
        engine.addOrder(order1);

        Courier c1(1, "22.2944, 114.1686");
        Courier c2(2, "22.2793, 114.1628");
        Courier c3(3, "22.3721, 114.1113");

        engine.addCourier(c1);
        engine.addCourier(c2);
        engine.addCourier(c3);

        int nearestId = engine.Nearest_courier(101);
        if (nearestId != -1) {
            cout << "Nearest courier for order 101: Courier #" << nearestId << '\n';
        } else {
            cout << "No available courier or order not found.\n";
        }

        // Edge-case check: unknown order ID
        int missingOrderId = engine.Nearest_courier(999);
        if (missingOrderId == -1) {
            cout << "Order 999 not found (handled cleanly).\n";
        }
    } catch (const exception& ex) {
        cerr << "Error during dispatch: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
