
# Dispatch Engine (COMP2113 Individual Project)

## 1. Student Information
* **Name:** Wong Chun Him
* **UID:** 3036390059

## 2. Application Overview & Features
The **Dispatch Engine** is a C++ command-line application that manages delivery orders and couriers using GPS coordinates (`latitude, longitude`) and assigns the closest courier to an order's pickup location using spherical Haversine distance (`kEarthRadius = 6371008.8`).

### Menu & Operational Features
* **Preloaded Sample Data (`main.cpp`):** Initializes sample order `#101` (`22.3814, 114.1889`) and couriers `#1` (`22.3810, 114.1875`) and `#2` (`22.3733, 114.1786`) on startup.
* **Add Order (Option `1`):** Prompts for an integer order ID and pickup GPS string (`lat, lon`) and stores a new `Order`.
* **Add Courier (Option `2`):** Prompts for an integer courier ID and GPS string (`lat, lon`) and stores a new `Courier`.
* **Find Nearest Courier (Option `3`):** Looks up the order ID, parses GPS coordinates (`parseLatLon`), calculates Haversine distances (`distanceMeters`) to registered couriers, and prints `Nearest Courier #<id>` or `Not found`.
* **List Records (Option `4`):** Displays all currently stored orders and couriers.
* **Exit (Option `0`):** Terminates the interactive loop cleanly.

## 3. Mapping to COMP2113 Coding Requirements
| Requirement | Implementation in Repository | Notes / Current Status |
| :--- | :--- | :--- |
| **Structured Data Organization** | Uses `std::vector` in `DispatchEngine` to store orders (`std::vector<std::unique_ptr<Order>>`) and couriers (`std::vector<Courier>`). | Suitable for dynamic order and courier lists. |
| **Dynamic Memory Management** | Uses `std::unique_ptr<Order>` via `std::make_unique` in `DispatchEngine::addOrder` for automatic, exception-safe ownership. | Managed via RAII without manual `delete` calls. |
| **File I/O (Persistence)** | Referenced in `Makefile` (`Storage.cpp`). | Ensure `Storage.cpp` is present or removed from `Makefile` before building. |
| **Multi-File Architecture** | Separates interface and implementation across `Order.h`/`.cpp`, `Courier.h`/`.cpp`, `DispatchEngine.h`/`.cpp`, `main.cpp`, and `Makefile`. | Clean modular separation across components. |
| **Non-Syllabus C++ Topic** | Uses smart pointers (`std::unique_ptr`), exception handling (`std::invalid_argument`, `std::out_of_range`), and Haversine spherical distance calculation (`distanceMeters`, `degToRad`). | Documented in `LEARNING_MATERIALS.md` and `AI_USAGE.md`. |

## 4. External / Header-Only Libraries
* None used; relies on the C++17 Standard Library.

## 5. Header & Standard Library Includes Across Source Files
* **`Order.h`:** `<string>` (plus `using namespace std;`)
* **`Order.cpp`:** `"Order.h"`, `<string>` (via `Order.h`)
* **`Courier.h`:** `<string>` (plus `using namespace std;`)
* **`Courier.cpp`:** `"Courier.h"`, `<string>` (via `Courier.h`)
* **`DispatchEngine.h`:** `<cmath>`, `<memory>`, `<string>`, `<utility>`, `<vector>`, `"Courier.h"`, `"Order.h"`
* **`DispatchEngine.cpp`:** `"DispatchEngine.h"`, `<stdexcept>` (plus headers transitively included from `DispatchEngine.h`)
* **`main.cpp`:** `"Courier.h"`, `"DispatchEngine.h"`, `"Order.h"`, `<iostream>`, `<limits>`, `<string>`

## 6. Compilation & Execution (CS Academy Ubuntu Server)
The `Makefile` compiles with:
```text
g++ -Wall -Wextra -pedantic-errors -std=c++17
```

To build and run:
```bash
make
./dispatch_sim
```
*(Note: If `Storage.cpp` is not yet in your folder, add `Storage.cpp` or remove it from `SRCS` in `Makefile` before running `make`.)*

## 7. Video Demonstration
* **Demo Video Link:** *[Insert Online Video Demonstration URL here — max 2 minutes]*
