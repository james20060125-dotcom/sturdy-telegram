

# Dispatch Engine Testing Report

## 1. Overview & Scope

This report documents test cases, simulated execution runs, and observations for the C++ dispatch system across `main.cpp`, `DispatchEngine.h`, `DispatchEngine.cpp`, `Order.h`, `Order.cpp`, `Courier.h`, `Courier.cpp`, and `Makefile`.

* **Core functionality tested:** Order and courier registration, nearest-courier lookup using Haversine distance (`kEarthRadius = 6371008.8`), GPS coordinate parsing (`parseLatLon`), and interactive CLI menu handling.

* **Simulation note:** The test runs below are logical walkthroughs traced directly from the current source code rather than compiled binary outputs.

## 2. Test Suite

| Test ID | Scenario | Input / Steps | Expected Outcome | Status (Simulated) | 
| ----- | ----- | ----- | ----- | ----- | 
| **TC-01** | Baseline nearest courier | Startup state with Order `#101` at `22.3814, 114.1889`, Courier `#1` at `22.3810, 114.1875`, Courier `#2` at `22.3733, 114.1786`; choose `3`, enter `101` | Courier `#1` is closer (\~150 m vs. \~1,382 m); prints `Nearest Courier #1` | Pass | 
| **TC-02** | Added order nearer second courier | Choose `1`, ID `102`, pickup `22.3740, 114.1795`; choose `3`, ID `102` | Courier `#2` is closer (\~120 m vs. \~1,246 m); prints `Nearest Courier #2` | Pass | 
| **TC-03** | No couriers registered | Start with empty `couriers`, add Order `201` (`22.3814, 114.1889`), choose `3`, ID `201` | `bestId` remains `-1`; prints `Not found` | Pass | 
| **TC-04** | Unknown order ID | Choose `3`, enter `999` | `nearestCourier(999)` returns `-1`; prints `Not found` | Pass | 
| **TC-05** | Missing comma in GPS | Choose `1` or `2` and enter `"22.3814 114.1889"` | `parseLatLon` throws `std::invalid_argument("missing comma in gps")`; caught in `main()` and prints `Error: missing comma in gps` | Pass | 
| **TC-06** | Non-numeric latitude | Choose `2`, enter GPS `"abc, 114.1889"` | `std::stod` throws `std::invalid_argument`; caught in `main()` and prints `Error: ...` | Pass | 
| **TC-07** | Latitude or longitude out of bounds | Choose `2`, enter GPS `"95.0, 114.1889"` or `"22.3814, -185.0"` | `parseLatLon` throws `std::out_of_range("gps out of range")`; caught in `main()` and prints `Error: gps out of range` | Pass | 
| **TC-08** | Non-integer menu input | Enter `"abc"` at main menu prompt | `cin >> choice` fails, `clearCin()` resets stream state, menu reprints cleanly | Pass | 

## 3. Simulated Execution Traces

### Simulation A: Baseline Nearest Courier (TC-01)

1. **Initialization (`main.cpp`):**

   * `orders` contains `#101` (`22.3814, 114.1889`).

   * `couriers` contains `#1` (`22.3810, 114.1875`) and `#2` (`22.3733, 114.1786`).

2. **Query Order `101` (Option `3` -> `101`):**

   * `nearestCourier(101)` locates `#101` and parses `(22.3814, 114.1889)`.

   * Distance to Courier `#1`: $\approx 150.2\text{ m}$ (`bestDist = 150.2`, `bestId = 1`).

   * Distance to Courier `#2`: $\approx 1,381.5\text{ m}$ (not smaller than `150.2`).

   * **Console output:** `Nearest Courier #1`

### Simulation B: Added Order Nearer Second Courier (TC-02)

1. **Add Order `102` (Option `1` -> `102` -> `22.3740, 114.1795`):**

   * `Order(102, "22.3740, 114.1795")` is pushed to `orders` via `std::make_unique`.

2. **Query Order `102` (Option `3` -> `102`):**

   * `nearestCourier(102)` finds `#102` and parses `(22.3740, 114.1795)`.

   * Distance to Courier `#1`: $\approx 1,246.4\text{ m}$ (`bestDist = 1246.4`, `bestId = 1`).

   * Distance to Courier `#2`: $\approx 120.4\text{ m}$ (`bestDist = 120.4`, `bestId = 2`).

   * **Console output:** `Nearest Courier #2`

### Simulation C: No Couriers Registered (TC-03)

1. **Setup with empty `couriers` and Order `201`:**

   * `couriers` is empty (`size() == 0`), and `orders` has `#201` at `(22.3814, 114.1889)`.

2. **Query Order `201` (Option `3` -> `201`):**

   * `nearestCourier(201)` finds `#201` and initializes `bestDist = -1.0`, `bestId = -1`.

   * The `for (const auto& c : couriers)` loop executes zero times, leaving `bestId` as `-1`.

   * `main()` sees `cid == -1` and prints `Not found`.

   * **Console output:** `Not found`

### Simulation D: Unknown Order ID (TC-04)

1. **Query non-existent Order `999` (Option `3` -> `999`):**

   * `nearestCourier(999)` scans `orders` for `o->getId() == 999`; `targetOrder` remains `nullptr`.

   * Returns `-1` immediately before parsing GPS or looping through `couriers`.

   * `main()` checks `cid != -1` (false) and prints `Not found`.

   * **Console output:** `Not found`

### Simulation E: Missing Comma in GPS (TC-05)

1. **Add Courier `#3` with malformed GPS (Option `2` -> `3` -> `22.3814 114.1889`):**

   * `addCourier` stores Courier `#3` without parsing GPS at insertion time.

2. **Run dispatch (Option `3` -> `101`):**

   * `nearestCourier(101)` iterates through `couriers`.

   * On Courier `#3`, `parseLatLon("22.3814 114.1889")` finds no comma (`s.find(',') == std::string::npos`) and throws `std::invalid_argument("missing comma in gps")`.

   * The `catch (const std::exception& e)` block in `main()` catches the exception and prints `Error: missing comma in gps`, then returns to the menu loop.

   * **Console output:** `Error: missing comma in gps`

### Simulation F: Non-Numeric Latitude (TC-06)

1. **Add Courier `#4` with non-numeric latitude (Option `2` -> `4` -> `abc, 114.1889`):**

   * Courier `#4` is added to `couriers`.

2. **Run dispatch (Option `3` -> `101`):**

   * `nearestCourier(101)` reaches Courier `#4` and calls `parseLatLon("abc, 114.1889")`.

   * `latStr` is `"abc"`, and `std::stod(latStr, &latEnd)` cannot convert it, throwing `std::invalid_argument`.

   * Caught in `main()` by `catch (const std::exception& e)`, printing `Error: ...` with the standard library message.

   * **Console output:** `Error: stod` (or implementation-specific `std::invalid_argument::what()`)

### Simulation G: Latitude or Longitude Out of Bounds (TC-07)

1. **Add Courier `#5` with out-of-range latitude or longitude (Option `2` -> `5` -> `95.0, 114.1889`):**

   * Courier `#5` is added to `couriers`.

2. **Run dispatch (Option `3` -> `101`):**

   * `nearestCourier(101)` calls `parseLatLon("95.0, 114.1889")`.

   * `lat` parses to `95.0`, which fails `lat < -90.0 || lat > 90.0` (similarly, a longitude outside `[-180.0, 180.0]` fails the longitude check).

   * Throws `std::out_of_range("gps out of range")`, caught in `main()`.

   * **Console output:** `Error: gps out of range`

### Simulation H: Non-Integer Menu Input (TC-08)

1. **Enter non-integer at main menu (`abc`):**

   * `cin >> choice` fails because `"abc"` is not an `int`, setting `cin`'s failbit.

2. **Stream recovery (`clearCin()`):**

   * `if (!(cin >> choice))` triggers `clearCin()`, clearing error flags and discarding invalid input up to `'\n'`, then executes `continue`.

   * The `while (true)` loop reprints the menu without throwing or exiting.

   * **Console output:** Menu prompt reappears cleanly

## 4. Defect & Edge-Case Notes

* **Build configuration mismatch (`Makefile`):** `SRCS` lists `Storage.cpp`, which is not present in the current file set; building with `make` will fail unless `Storage.cpp` is added or removed from `Makefile`.

* **Trailing characters in GPS strings (`DispatchEngine.cpp`):** `parseLatLon` checks `latEnd == 0` and `lonEnd == 0`, so strings like `"22.3814abc, 114.1889"` can partially parse instead of being rejected.

* **Deferred validation side effect (`DispatchEngine.cpp`):** Because `parseLatLon` runs inside `nearestCourier` rather than `addOrder`/`addCourier`, an invalid GPS string on one courier can cause `nearestCourier` for another order to throw.

* **Unused variable (`main.cpp`):** In the `choice == 1` branch, `string dropoff;` is declared and never used, and option `4` prints `" -> "` with an empty dropoff field.
