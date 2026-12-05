# Checkpoint #4 : Base Hierarchy, Overloaded `open()` & Mode-Scoped `auth`

> **Date** - 5 December 2026  
> **Status** - `Base` / `StandardBase` / `LedgerBase` Architecture & Mode-Scoped `auth` Established


## 📄 Overview
This checkpoint is the direct continuation of Checkpoint #3 following the October 15, 2026 documentation. It records the resolution of compile-time return-type constraints for `open()`, the establishment of `Base`, `StandardBase`, and `LedgerBase` with safe copy/move semantics, the overhaul of engine dependencies and circular includes, and the extraction of `auth` out of `Session` into mode-specific implementations.


## 🎯 Objective
Deliver mode-specific utility packages through the returned project handle while respecting C++ compile-time type constraints, eliminate dangling-reference risks across project handle copies/moves, clean up core engine include dependencies, and decouple authentication from `Base` and `Session`.


## 🛤️ Journey
### ⬇️ Started : Planning Mode-Shipped Extended Utilities
```
Planned the implementation of Extended utilities to be shipped separately by each mode to the returning Project class:
- Intended to fulfill users' functionality access needs per mode
```


### ⬇️ Encountered : Compile-Time Return Type Constraint
```
Recognized that the returning Project class type must be known at compile time:
- Cannot be assigned dynamically for a specific mode at runtime using templates
```


### ⬇️ Simultaneously : Overloaded `open()` & Automatic Detection System (ADS) Limitation
```
Understood that Project's open() function cannot provide an Automatic Detection System (ADS) for all mode types:
- No single constructing Project class can be returned while detecting the mode at runtime
- Overloaded open() per mode to resolve compile-time return types
```


### ⬇️ Established : `Base`, `StandardBase`, and `LedgerBase`
```
Established Base, StandardBase, and LedgerBase as the face of the returning Project class's utility packages:
- Session remains the core functionality for any created or opened project
- Base includes Session, Entries, and abstracted session member functions such as path(), runtime(), and history()
```


### ⬇️ Expanded : Mode Bases with Safe Construction & Copy/Move Semantics
```
Expanded StandardBase and LedgerBase with their individual utilities packaged and shipped to each overloaded create() and open() function:
- Accounted for default construction, copy/move capabilities, and assignment operations
- Smoothly avoided dangling pointers and references
```


### ⬇️ Overhauled : Engine Dependencies & Circular Includes
```
Cleaned up dependency structure across the core engine's body:
- Resolved circular #include issues
- Established a cleaner, more maintainable header layout
```


### ⬇️ Extracted : Mode-Dependent `auth` Utility
```
Extracted the auth member function and its components from Session, making it independent of Base and Session:
- Authentication is now mode-dependent
- Entries consult each mode's auth utilities for authentication-related tasks rather than retrieving auth from Session
- Reflects that auth is not universal across future modes
```


## ✅ Current Stage
1. **Overloaded Project Creation & Opening**
   - `create()` and `open()` are overloaded per mode, returning `StandardBase` or `LedgerBase` with compile-time type safety.
2. **Layered Project Handle Hierarchy**
   - `Base` encapsulates `Session`, `Entries`, and abstracted session accessors (`path()`, `runtime()`, `history()`), while `StandardBase` and `LedgerBase` ship mode-specific utilities.
3. **Reference-Safe Value Semantics**
   - Default construction, copy/move construction, and assignment operators are designed to prevent dangling pointers and references.
4. **Clean Include Graph & Mode-Scoped `auth`**
   - Circular includes are resolved, and `auth` lives in mode-specific utilities rather than `Session` or `Base`.


## 🪴 Looking Ahead
Next potential and most probable focus:
- Implementation of **Rulesets** and **Category Profiling** in the actual system.