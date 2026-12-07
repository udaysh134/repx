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

## 2. Rulesets & Category Profiling

### Rulesets (Required for `REP`)
- **Purpose:** Prevent arbitrary or vague `REP` entries by anchoring every `+1` / `-1` reputation delta to a pre-defined `POSITIVE` or `NEGATIVE` rule (`ruleId`), while keeping `reason` for specific event context.
- **Project Invariant:** At least one positive rule and one negative rule must exist before `REP` entries can be recorded (enforced at project creation or prior to first `REP`).
- **Planned Engine/Schema Additions:**
  - Rule lifecycle entries (e.g., `RULE_CREATE`, `RULE_DEACTIVATE`, `RULE_REACTIVATE` or `RULESET_UPDATE`) in `StandardEntry` / `LedgerEntry` and `canonicalStrings.jsonc`.
  - `rules` collection in `StandardRuntime` / `LedgerRuntime` (`id`, `name`, `description`, `direction`, `active`).
  - `ruleId` field on `REP` entries, validated on `append`/`replay` (rule must exist, be active, and match `delta` direction).

### Category Profiling (Optional Qualitative Traits)
- **Purpose:** Allow owners/admins to rate subjects (`1–5` stars, or `0` for unrated) across qualitative categories (e.g., *Creativity*, *Hard-working*, *Carelessness*) with `POSITIVE` (`↑`) or `NEGATIVE` (`↓`) display polarity.
- **Separation from Leaderboard:** Category ratings **do not** affect the numeric leaderboard score or `A–E` grade, keeping leaderboard rankings free of subjective rating bias.
- **Planned Semantics:**
  - **Optional:** Projects may have zero categories; unrated categories display as unrated (`0` / `—`).
  - **Latest-value-wins (no time expiration):** Updated via append-only `CATEGORY_RATE` entries (preserving full audit history of who rated what and when without clock-dependent state).

---

## 3. Other Planned Engine / API Milestones

- **Enum ↔ String Conversion Helpers:** Add `toString()` / `fromString()` helpers for `Mode` (`"STANDARD"`, `"LEDGER"`), `Role`, `Rating` (`A`–`E`), `Polarity`, and `Entry` during `.cpp` serialization and `replay()` implementation—populating `*Runtime`'s `std::string`/`char` fields from `*Entry` enums.
- **Role & Lifecycle Implementation:** Implement `SB_User` / `LB_User` (`Owner`, `Admin`, `Subject`, `rename`) and `StandardBase` / `LedgerBase` (`archive`, `unarchive` enforcing the two-archive lifetime rule).
- **Cryptographic Layer:** Finalize C++ libraries for SHA-256 + Ed25519 (Ledger mode) and password hashing (Standard mode).
- **Persistence, Replay & Chain-Locking:** Implement `.repx` JSON serialization, `Project::open` history replay into `Runtime`, `Entries` staging (`append`, `pop`, `save`, `discard`), and automatic `TAIL` appending on Ledger save.
- **Customizable Report / Leaderboard Export:** Engine-owned export supporting `leaderboard.md`, PDF, Excel, CSV, image, and user-customizable data selection.
- **Project Config / Settings Schema:** Define fields for `ConfigUpdate::Config` and `Runtime::Meta::Settings`.
- **UI Integration & Repo Cleanup:** Connect `engine/` to `src/tui/`, `src/cli/`, and `src/gui/`, and update `README.md`, `STRUCTURE.md`, and `Makefile`.