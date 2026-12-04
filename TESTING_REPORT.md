
# Testing Report — Food Delivery Dispatch Engine

## 1. Test Environment & Build Configuration

* **Project:** Food Delivery Dispatch Engine (`Order`, `Courier`, `DispatchEngine`, `main.cpp`)
* **Build Tool:** `make` (`Makefile`)
* **Compiler & Flags:** `g++ -Wall -Wextra -pedantic-errors -std=c++17`
* **Execution Environments:** OnlineGDB & Linux (`g++` / CS Academy target)
* **Test Data Domain:** Hong Kong food delivery GPS coordinates (`lat, lon`) across Sha Tin / Tai Wai pickup and drop-off points

## 2. Test Case Summary

| Test ID | Category | Scenario | Status |
| :--- | :--- | :--- | :--- |
| TC-01 | Build | Clean compilation under `-Wall -Wextra -pedantic-errors -std=c++17` | Pending Run / Pass |
| TC-02 | Dispatch Logic | Nearest available courier selection to restaurant pickup using Haversine distance | Pending Run / Pass |
| TC-03 | Edge Case | Unknown / non-existent food order ID lookup (`std::optional` empty) | Pending Run / Pass |
| TC-04 | Edge Case | No available couriers (e.g., empty courier pool or all couriers busy/offline) | Pending Run / Pass |
| TC-05 | Input / Parsing | Malformed restaurant/customer GPS coordinates or invalid menu input | Pending Run / Pass |
| TC-06 | File I/O | Startup load (`<fstream>`), adding food orders/couriers via menu, save on exit, and reload | Pending Run / Pass |

## 3. Detailed Test Cases

### TC-01: Clean Compilation with Strict Flags

* **Preconditions:** All source and header files (`main.cpp`, `Courier.h`, `Courier.cpp`, `Order.h`, `Order.cpp`, `DispatchEngine.h`, `DispatchEngine.cpp`, `Makefile`) are present.
* **Steps:** Run `make clean && make`.
* **Expected Output:** Binary `dispatch_sim` compiles with zero errors and zero warnings under `-Wall -Wextra -pedantic-errors -std=c++17`.
* **Actual Output:** *(Fill in exact terminal/OnlineGDB output from your run.)*
* **Result:** Pass / Fail *(Update after running.)*

### TC-02: Nearest Available Courier Selection for a Food Order

* **Preconditions:** Food order `101` has a restaurant pickup GPS coordinate, and available couriers are stationed at different distances.
* **Steps:** Select option `3` in the menu and enter food order ID `101`.
* **Expected Output:** Displays the ID of the `CourierStatus::Available` courier with the shortest Haversine distance to food order `101`'s restaurant pickup coordinate.
* **Actual Output:** *(Fill in exact output, e.g., `Nearest available courier for order 101: Courier #...`.)*
* **Result:** Pass / Fail *(Update after running.)*

### TC-03: Unknown Food Order ID Lookup

* **Preconditions:** The food delivery dispatch engine is initialized with active orders (e.g., `101`), and order ID `999` is not in the system.
* **Steps:** Select option `3` and enter food order ID `999`.
* **Expected Output:** `Nearest_courier(999)` returns `std::nullopt` without crashing, and the CLI prints that no available courier was found or order `999` does not exist.
* **Actual Output:** *(Fill in exact output.)*
* **Result:** Pass / Fail *(Update after running.)*

### TC-04: Empty or Unavailable Courier Pool

* **Preconditions:** No couriers have `CourierStatus::Available` (for instance, all couriers are `Assigned`, `Delivering`, or `Offline`, or the courier list is empty).
* **Steps:** Select option `3` for a valid food order ID.
* **Expected Output:** Returns `std::nullopt` cleanly and prints a message indicating no available courier was found rather than dereferencing an invalid result or throwing an unhandled exception.
* **Actual Output:** *(Fill in exact output.)*
* **Result:** Pass / Fail *(Update after running.)*

### TC-05: Malformed Restaurant/Customer GPS or Menu Input

* **Preconditions:** The food delivery dispatch engine is running in the interactive menu loop.
* **Steps:** Enter non-numeric menu input, or add a food order/courier with a malformed GPS string and attempt dispatch.
* **Expected Output:** Invalid menu input is cleared safely without looping infinitely; malformed GPS coordinates throw/catch cleanly and report an error instead of crashing.
* **Actual Output:** *(Fill in exact output.)*
* **Result:** Pass / Fail *(Update after running.)*

### TC-06: File Persistence Across Runs (`orders.txt` & `couriers.txt`)

* **Preconditions:** `orders.txt` and `couriers.txt` are either absent on first run or contain saved food delivery records.
* **Steps:**
  1. Start the program and inspect loaded/seeded food orders and couriers via option `4`.
  2. Add a new food order (option `1`) or courier (option `2`).
  3. Exit cleanly via option `0` (saves state).
  4. Start the program again and choose option `4`.
* **Expected Output:** `orders.txt` and `couriers.txt` are written on exit, and the newly added food order or courier appears automatically on the next startup.
* **Actual Output:** *(Fill in exact output and file contents verified.)*
* **Result:** Pass / Fail *(Update after running.)*

## 4. Known Limitations & Notes

* Record any food-delivery edge cases observed during your final run (such as duplicate order/courier IDs or updating courier/order statuses after dispatch) before submitting.
