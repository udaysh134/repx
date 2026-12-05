# Checkpoint #3 : Project API, EntOPS & Mode Schemas

> **Date** - 5 December 2026  
> **Status** - EntOPS Schemas, Auth Utility & Utility Segregation Finalized


## 📄 Overview
This checkpoint records the progression of the Project API, the creation of **EntOPS** (*Entries Operations Processing System*), the resolution of signature handling via the `auth` utility, and the finalization of mode schemas and utility segregations across Standard and Ledger modes.


## 🎯 Objective
Establish how the returned Project API exposes dot-chained operations to users, unify direct and indirect entry execution under EntOPS, eliminate redundant per-operation signature inputs, and finalize EntOPS mode schemas alongside a three-tier utility classification.


## 🛤️ Journey
### ⬇️ Started from : Exploring Project API & Initial Utilities
```
Explored multiple approaches for implementing the Project API:
- Created initial utilities such as info and users (users.sub, owner, admin)
- Formed an initial mind map of how the returned project exposes dot-chained functionalities to the user
```


### ⬇️ Encountered : Two-Face API Contradiction
```
Faced a design contradiction over how commands should be exposed to API users:
- Via entries and its sub-groups (Direct / Hard mode)
- Or via individual utility functions (Indirect / Soft mode)
```


### ⬇️ Landed : Dual-Surface API (Direct & Indirect)
```
Decided that both paths should be part of RepX:
- Indirect methods (e.g., myProj.unarchive()) for newcomer ease of use
- Direct methods (e.g., myProj.entries.append(UNARCHIVE)) for a consistent route for experienced users
- Direct methods handle the internal implementation of indirect methods
```


### ⬇️ Implemented : Centralized Entries Processing System
```
Built a processing system for Entries (similar to the Context Registry system):
- Processes entries for both the Engine and users from one central place to simplify management
```


### ⬇️ Named : EntOPS (Entries Operations Processing System)
```
Formalized the system as EntOPS (Entries Operations Processing System):
- Exposed only user-facing data fields as public
- Kept Engine-facing internals private, friending Engine classes for exclusive internal access
```


### ⬇️ Came across : The `sig` (Signature) Field Dilemma
```
Evaluated how the "sig" (signature) data field should be handled:
- Whether to expose it so users supply a key on every operation
- Or recognize authentication upfront as a first step, asking for the private key once and removing redundancy
```


### ⬇️ Created : `auth` Utility
```
Introduced the auth utility to replace redundant per-operation "sig" inputs:
- Provided authenticate(), unauthenticate(), getAuthUser(), and isAuthenticated()
```


### ⬇️ Encountered : Rulesets & Category Profiling (August 2026 Research)
```
Identified the need for two new features during RepX research in August 2026:
- Rulesets: an integrity system governing user reputations
- Category Profiling: an additional evaluation criterion for subjects
```


### ⬇️ Finalized : EntOPS Mode Schemas & Three-Tier Utility Segregation
```
Finalized mode schemas for EntOPS across both Standard and Ledger modes and evaluated utilities under three segregations:
- Foundational: archive(), unarchive()
- Integral: info.name/description()/owner(), entries.append()/pop(), session.path()/history()
- Extensible: config.update(), users.rename(), user.admin.assign(), user.subject.create()
```


## ✅ Current Stage
1. **Dual-Surface Project API**
   - Both indirect convenience calls and direct `entries.append(...)` calls are supported, with direct entry operations backing indirect ones internally.
2. **EntOPS Encapsulation**
   - Standard and Ledger EntOPS schemas are finalized, separating public user-supplied fields from private Engine-managed internals.
3. **Session-Level Authentication (`auth`)**
   - `auth` handles authentication state once per session, removing redundant signature parameters from individual entry calls.
4. **Classified Utility Surface**
   - Project utilities are organized into Foundational, Integral, and Extensible groups.
5. **Identified Feature Additions**
   - Rulesets and Category Profiling are recognized from August 2026 research for integration into the RepX system.