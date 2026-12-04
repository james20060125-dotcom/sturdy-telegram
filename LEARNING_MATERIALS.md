[self_learned_topic_learning_materials.md](https://github.com/user-attachments/files/35875771/self_learned_topic_learning_materials.md)
# Self-Learned C++ Topic: Smart Pointers (`std::unique_ptr`), Exception Handling, Haversine Distance Calculation, and Modular Architecture

## 1. Overview & Self-Learning Context

In alignment with the **COMP2113 Programming Technologies** project requirements, I used AI tools as a self-learning assistant to explore, understand, and apply C++ features beyond basic procedural coding—specifically **exclusive ownership with `std::unique_ptr` and `std::make_unique`**, **exception-based input validation (`std::invalid_argument` and `std::out_of_range`)**, **spherical Haversine distance calculation (`distanceMeters`)**, and **multi-file C++17 modular design**.

Rather than copying code blindly, I used AI explanations to break down how each concept works, trace ownership and control flow, and verify how each feature behaves in my Dispatch Engine application (`Order`, `Courier`, `DispatchEngine`, and `main.cpp`).

## 2. Core Concept 1: Exclusive Ownership with `std::unique_ptr`

### What It Is

`std::unique_ptr<T>` (from `<memory>`) is a smart pointer that maintains **single, exclusive ownership** of a dynamically allocated object. When the `std::unique_ptr` goes out of scope or is destroyed—including when a vector of `std::unique_ptr`s is destroyed—the owned object is automatically deleted (`delete`), preventing memory leaks without manual `delete` calls.

`std::make_unique<T>(args...)` constructs the object and wraps it in a `std::unique_ptr<T>` in a single expression.

### Why I Use It Here

In `DispatchEngine.h` and `DispatchEngine.cpp`, orders are stored in a collection of smart pointers (`std::vector<std::unique_ptr<Order>> orders`). Using `std::unique_ptr<Order>` makes ownership explicit: `DispatchEngine` owns the `Order` instances for its lifetime, and callers inspect orders via references or pointers rather than taking raw ownership.

### Code Example from Project (`DispatchEngine.h` & `DispatchEngine.cpp`)

```cpp
// In DispatchEngine.h
#include <memory>
#include <vector>
#include "Order.h"

class DispatchEngine {
private:
    std::vector<std::unique_ptr<Order>> orders;
public:
    void addOrder(const Order& order);
    const std::vector<std::unique_ptr<Order>>& getOrders() const;
};
```

```cpp
// In DispatchEngine.cpp
void DispatchEngine::addOrder(const Order& order) {
    orders.push_back(std::make_unique<Order>(order));
}
```

### Key Takeaways & Pitfalls

* A `std::unique_ptr` cannot be copied (`std::unique_ptr<Order> b = a;` is ill-formed); it must be moved (`std::move`) if transferred.

* Returning `const std::vector<std::unique_ptr<Order>>&` from `getOrders()` allows read-only iteration in `main.cpp` without transferring ownership.

* Always check pointers before dereferencing (`if (o)` in `main.cpp` and `DispatchEngine.cpp`).

## 3. Core Concept 2: Exception-Based Validation in `parseLatLon`

### What It Is

Instead of relying solely on sentinel return values or silent failures for invalid data, C++ exceptions (`<stdexcept>`) report error conditions by throwing an exception object and unwinding the call stack until caught by a matching `try ... catch` block.

### How It Works in the Dispatch Engine

`DispatchEngine::parseLatLon(const std::string& s)` parses a `"lat, lon"` string into a `std::pair<double, double>`:

1. Checks for a comma (`s.find(',') == std::string::npos`) and throws `std::invalid_argument` if absent.

2. Uses `std::stod` with character-parsed counts (`latEnd`, `lonEnd`) and checks `std::isfinite` so non-numeric or non-finite strings throw `std::invalid_argument`.

3. Validates geographic bounds (`lat` in `[-90.0, 90.0]`, `lon` in `[-180.0, 180.0]`) and throws `std::out_of_range` if out of bounds.

4. `main.cpp` wraps menu actions in `try { ... } catch (const exception& e)` so invalid GPS input reports an error message instead of crashing the program.

### Code Example from Project (`DispatchEngine.cpp`)

```cpp
std::pair<double, double> DispatchEngine::parseLatLon(const std::string& s) {
    size_t comma = s.find(',');
    if (comma == std::string::npos) {
        throw std::invalid_argument("missing comma in gps");
    }

    size_t latEnd = 0;
    size_t lonEnd = 0;
    std::string latStr = s.substr(0, comma);
    std::string lonStr = s.substr(comma + 1);

    double lat = std::stod(latStr, &latEnd);
    double lon = std::stod(lonStr, &lonEnd);

    if (latEnd == 0 || lonEnd == 0 || !std::isfinite(lat) || !std::isfinite(lon)) {
        throw std::invalid_argument("bad gps number");
    }
    if (lat < -90.0 || lat > 90.0 || lon < -180.0 || lon > 180.0) {
        throw std::out_of_range("gps out of range");
    }
    return {lat, lon};
}
```

### Key Takeaways & Pitfalls

* Catch by `const std::exception&` to avoid object slicing and handle standard exceptions uniformly.

* When an exception is thrown inside `nearestCourier`, stack unwinding automatically cleans up local variables and `std::unique_ptr`s properly.

## 4. Core Concept 3: Spherical Distance Calculation with the Haversine Formula

### What It Is

Because Earth is approximately spherical rather than a flat Cartesian plane, straight-line Euclidean distance on raw `(latitude, longitude)` degrees does not accurately measure real-world ground distance—especially across longitudes where physical spacing per degree shrinks toward the poles. The **Haversine formula** computes the great-circle distance between two points on a sphere using their latitudes and longitudes.

### Mathematical Formulation

Given two GPS coordinates $(\phi_1, \lambda_1)$ and $(\phi_2, \lambda_2)$ converted from degrees to radians via $\text{rad}(\theta) = \theta \cdot \frac{\pi}{180}$:

$$
\Delta\phi = \phi_2 - \phi_1, \quad \Delta\lambda = \lambda_2 - \lambda_1
$$

$$
h = \sin^2\left(\frac{\Delta\phi}{2}\right) + \cos(\phi_1)\cos(\phi_2)\sin^2\left(\frac{\Delta\lambda}{2}\right)
$$

$$
d = 2R \cdot \operatorname{atan2}\left(\sqrt{h}, \sqrt{1 - h}\right)
$$

where $R = \text{kEarthRadius} = 6371008.8\text{ m}$ is the mean Earth radius in meters.

### How It Works in the Dispatch Engine

In `DispatchEngine.h` and `DispatchEngine.cpp`:

1. `degToRad` converts latitude and longitude values from degrees to radians.

2. `DispatchEngine::distanceMeters(const GpsPoint& a, const GpsPoint& b)` computes $h$ using `<cmath>` functions (`std::sin`, `std::cos`, `std::sqrt`, `std::atan2`).

3. Clamping `h` to $[0.0, 1.0]$ guards against minor floating-point rounding drift before taking $\sqrt{1 - h}$.

4. `DispatchEngine::nearestCourier(int orderId)` compares the Haversine distance from the target order's pickup point to every courier's current GPS position and tracks the minimum distance (`bestDist`) and corresponding courier ID (`bestId`).

### Code Example from Project (`DispatchEngine.h` & `DispatchEngine.cpp`)

```cpp
// In DispatchEngine.h
constexpr double kEarthRadius = 6371008.8;
constexpr double kPi = 3.14159265358979323846;

constexpr double degToRad(double deg) {
    return deg * (kPi / 180.0);
}
```

```cpp
// In DispatchEngine.cpp
double DispatchEngine::distanceMeters(const GpsPoint& a, const GpsPoint& b) {
    double lat1 = degToRad(a.latDeg);
    double lon1 = degToRad(a.lonDeg);
    double lat2 = degToRad(b.latDeg);
    double lon2 = degToRad(b.lonDeg);

    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    double sLat = std::sin(dLat / 2.0);
    double sLon = std::sin(dLon / 2.0);
    double h = sLat * sLat + std::cos(lat1) * std::cos(lat2) * sLon * sLon;
    if (h < 0.0) h = 0.0;
    if (h > 1.0) h = 1.0;

    return 2.0 * kEarthRadius * std::atan2(std::sqrt(h), std::sqrt(1.0 - h));
}
```

### Key Takeaways & Pitfalls

* Standard `<cmath>` trigonometric functions expect radians, so forgetting `degToRad` produces inaccurate distances.

* Using `std::atan2(std::sqrt(h), std::sqrt(1.0 - h))` is numerically better conditioned for small distances (such as couriers a few hundred meters away) than `std::asin(std::sqrt(h))`.

* Clamping `h` to $[0.0, 1.0]$ prevents `1.0 - h` from becoming slightly negative due to floating-point rounding and producing `NaN` in `std::sqrt`.

## 5. Core Concept 4: Multi-File C++ Architecture & Header Guards

### What It Is

Splitting a C++ program into header files (`.h`), implementation files (`.cpp`), and a driver (`main.cpp`) improves maintainability and separate compilation. Header guards (`#ifndef ... #define ... #endif`) prevent multiple-definition errors when a header is included across multiple translation units.

### How I Applied It Here

* `Order.h` / `Order.cpp` encapsulates order ID and pickup GPS data.

* `Courier.h` / `Courier.cpp` encapsulates courier ID and current GPS position.

* `DispatchEngine.h` / `DispatchEngine.cpp` manages collections, coordinate parsing, Haversine distance (`distanceMeters`), and nearest-courier selection (`nearestCourier`).

* `main.cpp` provides the interactive CLI loop and stream cleanup (`clearCin`).

## 6. Additional Recommended Learning Materials (For Self-Study & Future Expansion)

To continue self-learning alongside the COMP2113 specification and expand this codebase, here are additional study topics and reference areas I plan to explore:

1. **`std::unique_ptr` Move Semantics & `std::move`:** How to transfer ownership cleanly (for example, moving a `std::unique_ptr<Order>` into a dispatched/completed list) and why moved-from pointers become `nullptr`.

2. **Stream State & Input Validation in C++ (`std::cin`):** How `failbit`, `cin.clear()`, and `cin.ignore()` work together when users enter non-numeric values for IDs or menu choices.

3. **File I/O with `std::fstream` (`Storage.cpp`):** Reading and writing structured order and courier records on startup and exit so data persists across runs (linking to the `Storage.cpp` target in `Makefile`).

4. **Haversine Formula vs. Equirectangular / Vincenty Models:** Comparing computational speed and accuracy trade-offs for short-range urban dispatch versus long-distance routing.

5. **Other COMP2113 Non-Syllabus Topics:**

   * `std::optional` for representing "no nearest courier found" without relying solely on `-1` magic numbers.

   * `std::unordered_map` for $O(1)$ average lookup of orders or couriers by ID as records grow.

   * Polymorphism / inheritance or design patterns if adding different order priorities or vehicle types.
