#include "Courier.h"
#include "DispatchEngine.h"
#include "Order.h"

#include <iostream>
#include <limits>
#include <string>

using namespace std;

void clearCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    DispatchEngine engine;
    engine.addOrder(Order(101, "22.3814, 114.1889"));
    engine.addCourier(Courier(1, "22.3810, 114.1875"));
    engine.addCourier(Courier(2, "22.3733, 114.1786"));

    while (true) {
        cout << "\n1. Add order\n2. Add courier\n3. Find nearest courier\n4. List\n0. Exit\n";
        cout << "What may I help you today?\n";
        cout << "Enter : "<< "\n";
        int choice;
        if (!(cin >> choice)) {
            clearCin();
            continue;
        }
        clearCin();

        try {
            if (choice == 1) {
                int id;
                string pickup, dropoff;
                cout << "Order ID: ";
                cin >> id;
                clearCin();
                cout << "Pickup (lat, lon): ";
                getline(cin, pickup);
                engine.addOrder(Order(id, pickup));
            } else if (choice == 2) {
                int id;
                string gps;
                cout << "Courier ID: ";
                cin >> id;
                clearCin();
                cout << "GPS (lat, lon): ";
                getline(cin, gps);
                engine.addCourier(Courier(id, gps));
            } else if (choice == 3) {
                int orderId;
                cout << "Order ID: ";
                cin >> orderId;
                clearCin();
                int cid = engine.nearestCourier(orderId);
                if (cid != -1) {
                    cout << "Nearest Courier #" << cid << '\n';
                } else {
                    cout << "Not found\n";
                }
            } else if (choice == 4) {
                cout << "Orders:\n";
                for (const auto& o : engine.getOrders()) {
                    if (o) {
                        cout << "  #" << o->getId() << " (" << o->getPickupGps() << " -> " << ")\n";
                    }
                }
                cout << "Couriers:\n";
                for (const auto& c : engine.getCouriers()) {
                    cout << "  #" << c.getId() << " (" << c.getGps() << ")\n";
                }
            } else if (choice == 0) {
                break;
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }

    return 0;
}
