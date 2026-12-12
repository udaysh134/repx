# RepX — Engine & API Future Plans

> **Note:** This document captures planned designs and upcoming work for the RepX Engine / API. Items listed here are **not yet implemented**—check [AI.md](file:///D:/My%20Work/Coding%20Work/Git/repx/AI.md) and the `engine/` headers for current implementation status.

---

## 1. Modular Permission System (Table-Driven RBAC + Target Scopes)

### Goal
Provide a dynamic, mode-modular permission validation system so operations (such as `USER_RENAME`, `REP`, `ADMIN_ASSIGN`, `UPDATE_CRED`, `ARCHIVE`) do not scatter hardcoded `if/else` role checks across `SB_User`, `LB_User`, `StandardBase`, or `LedgerBase`.

### Proposed Design
1. **Shared Building Blocks (`engine/common/`):**
   - **`ActorRole`**: `OWNER`, `ADMIN` (roles of authenticated signers).
   - **`Action`**: `USER_RENAME`, `SUBJECT_CREATE`, `SUBJECT_DEACTIVATE`, `SUBJECT_REACTIVATE`, `REP`, `ADMIN_ASSIGN`, `ADMIN_REVOKE`, `ADMIN_RESTORE`, `UPDATE_CRED`, `PROJECT_UPDATE`, `CONFIG_UPDATE`, `ARCHIVE`, `UNARCHIVE`, `TRANSFER_OWNERSHIP`.
   - **`TargetScope` (bitmask):**
     - `NONE` — project-wide action with no target user (e.g., `ARCHIVE`, `PROJECT_UPDATE`)
     - `SELF` — `actorUid == targetUid`
     - `SUBJECT` — target is a subject in `runtime.subjects`
     - `ADMIN` — target is an admin in `runtime.signers`
     - `OWNER` — target is the owner in `runtime.signers`

2. **Declarative Policy Table per Mode (`standard_permissions.hpp` / `ledger_permissions.hpp`):**
   Each mode defines a `constexpr` rule table mapping `(ActorRole, Action) -> AllowedTargetScopes`:
   ```cpp
   // Illustrative example:
   { Role::OWNER, Action::USER_RENAME, TargetScope::SELF | TargetScope::ADMIN | TargetScope::SUBJECT },
   { Role::ADMIN, Action::USER_RENAME, TargetScope::SELF | TargetScope::SUBJECT }, // cannot rename other admins or owner

   { Role::OWNER, Action::UPDATE_CRED, TargetScope::SELF | TargetScope::ADMIN },
   { Role::ADMIN, Action::UPDATE_CRED, TargetScope::SELF },

   { Role::OWNER, Action::ADMIN_ASSIGN, TargetScope::NONE },
   { Role::ADMIN, Action::REP,          TargetScope::SUBJECT },
   ```

3. **Single Shared Evaluator Helper:**
   - `canPerform(runtime, actorUid, action, std::optional<userID_t> targetUid)`:
     1. Verifies `actorUid` is an active signer in `runtime.signers` and resolves their `ActorRole`.
     2. If `targetUid` is provided, resolves whether it is `SELF`, `SUBJECT`, `ADMIN`, or `OWNER`.
     3. Looks up `(actorRole, action)` in that mode's policy table and checks whether the resolved target scope bit is allowed.

4. **Tamper-Resistance Note:**
   - Policy tables should remain **compile-time (`constexpr`) per mode/schema version** rather than an external editable config file, preventing local tampering in Ledger mode. Any future per-project permission overrides should be recorded via signed `CONFIG_UPDATE` entries.

5. **Central Entry Field Requirement Table (`isReasonRequired`):**
   - Entry structs keep `reason` as `std::optional<std::string>` (serializing to `null` when omitted) so schema types remain stable.
   - A single `constexpr` policy table per mode (`isReasonRequired(EntryType) -> bool`) centrally controls which entry types require a non-empty `reason` vs. allowing `null`, so toggling requirements later is a one-line change.

---

## 2. Rulesets & Dimensions — Implementation Rules

*(Entry and runtime schemas for Rulesets and Dimensions are declared in `engine/`; the validation and lifecycle rules below remain to be implemented in `.cpp`.)*

### Rulesets (`REP` Validation)
- Require at least one `POSITIVE` or `NEGATIVE` ruleset before `REP` entries can be recorded.
- Validate on `append`/`replay` that the referenced `rid` exists, is `active`, and its `polarity` matches `Delta` (`-1` / `+1`).

### Dimensions (`RATE` & Cooldown Validation)
- **Eager initialization:** On `DIMENSION_CREATE` and `SUBJECT_CREATE`, pre-populate `{ did: 0.0 }` in `SubjectsOBJ::ratings` (`0.0` = unrated) and `{ did: [] }` in `dimHist` under the dimension's polarity.
- **Magnitude & polarity check:** Validate that `Rate::_03_magnitude` (`-5..-1` or `1..5`, excluding `0`) matches the target dimension's `polarity`.
- **Cooldowns & clock-tampering checks:**
  - Enforce `GENESIS.settings.cooldown >= 86400000` (24 hours) on `create()` and `replay()`, and keep `cooldown` immutable (rejected by `CONFIG_UPDATE`).
  - Validate `RATE.expiryAt == RATE.timestamp + settings.cooldown` and enforce active signer + subject-dimension cooldowns (`Session::cooldowns`).
  - Detect timestamp-decrement anomalies per author during `replay()`.
  - Future: allow customizable `cooldown` (with an upper-bound cap) in `Project_Create` (`std::optional<timeMS_t>` defaulting to `86400000`).

---

## 3. Other Planned Engine / API Milestones

- **Enum ↔ String / Int Conversion Helpers:** Add `toString()` / `fromString()` helpers for `Mode` (`"STANDARD"`, `"LEDGER"`), `Role`, `Rank` (`A`–`E`), `Polarity`, and `Entry`, plus validated `static_cast<std::int8_t>` serialization for `Delta` and `Magnitude`.
- **Role & Lifecycle Implementation:** Implement `SB_User` / `LB_User` (`Owner`, `Admin`, `Subject`, `rename`) and `StandardBase` / `LedgerBase` (`archive`, `unarchive` enforcing the two-archive lifetime rule).
- **Cryptographic Layer:** Finalize C++ libraries for SHA-256 + Ed25519 (Ledger mode) and password hashing (Standard mode).
- **Persistence, Replay & Chain-Locking:** Implement `.repx` JSON serialization, `Project::open` history replay into `Runtime`, `Entries` staging (`append`, `pop`, `save`, `discard`), and automatic `TAIL` appending on Ledger save.
- **Customizable Report / Leaderboard Export:** Engine-owned export supporting `leaderboard.md`, PDF, Excel, CSV, image, and user-customizable data selection.
- **Project Config / Settings Schema:** Define fields for `ConfigUpdate::Config` and `Runtime::Meta::Settings`.
- **UI Integration & Repo Cleanup:** Connect `engine/` to `src/tui/`, `src/cli/`, and `src/gui/`, and update `README.md`, `STRUCTURE.md`, and `Makefile`.