
# AI Usage Log and Declaration

## 1. AI Tools & Models Used

* **Model / Assistant:** Gemini (Web)
* **Role in Project:** Used as a study helper and debugging assistant for learning C++ commands/features, designing test cases, and tracing issues in the Dispatch Engine codebase.

## 2. Prompt & Interaction Log

### Entry 1: Learning New C++ Commands, Features & Concepts

* **What I asked:** I humbly asked AI to explain new C++ concepts and standard library tools used in the project—such as `std::unique_ptr` and `std::make_unique`, exception throwing/catching (`std::invalid_argument`, `std::out_of_range`), and Haversine distance calculation (`std::sin`, `std::cos`, `std::atan2`, `std::sqrt`, `constexpr`).
* **How AI helped:** Broke down how the syntax and math work step-by-step and showed how each piece connects to `Order`, `Courier`, `DispatchEngine`, and `main.cpp`.

### Entry 2: Generating Test Cases & Simulating Runs

* **What I asked:** I asked AI for test cases and simulated execution traces to check normal dispatch lookups, missing orders/couriers, invalid GPS strings, and bad menu inputs.
* **How AI helped:** Suggested structured test cases (`TC-01` through `TC-08`) covering normal flows, boundary/error cases, and CLI input recovery, and walked through expected outputs step by step.

### Entry 3: Debugging & Spotting Edge Cases

* **What I asked:** I asked AI to help trace runtime behavior and point out potential bugs or rough spots in the code.
* **How AI helped:** Highlighted edge cases to watch for, such as `Storage.cpp` being listed in `Makefile` while not yet present in the source files, GPS validation happening inside `nearestCourier` rather than when adding records, potential trailing characters in `std::stod` parsing, and an unused `dropoff` variable in `main.cpp`.

## 3. Verification & Reflection

* Whenever AI explained a command, test case, or bug, I checked the explanation against my actual `.h` and `.cpp` files and verified how the program behaved during testing.
* Using AI for study, test ideas, and debugging helped me understand the code better while keeping ownership of the final project in my own hands.
