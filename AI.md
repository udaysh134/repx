# RepX — AI Knowledge Base

> **Living Document Notice:** This file is the central onboarding and architectural reference for AI-assisted development on RepX. Keep it accurate, concise, and current by updating affected sections directly when architectural decisions, component relationships, or implementation status change. Do not append chronological changelogs.

---

## 1. What RepX Is

**RepX** is a local-first, portable reputation system built in **C++20** around an **append-only ledger architecture**.

- **Core objective:** Enforce accountability, traceability, and tamper-resistance over convenience. Scores are never directly edited; every reputation change or administrative action is recorded as an append-only event with a mandatory reason, author, and timestamp.
- **Data format:** Single `.repx` project files containing structured JSON. (Older references to `repboard.json` and file-level encryption in `README.md` are obsolete.)
- **Two operating modes:**
  - **Ledger Mode (Primary):** Designed for environments where maintainers/admins must be cryptographically accountable. Uses hash chaining (`prevHash` → `hash`), digital signatures (`sig`), keypair-based authentication (`ROTATE_KEY`), runtime `tampered`/`terminated` tracking, and `TAIL` chain-locking on save.
  - **Standard Mode (Convenience):** Derived by stripping cryptographic chaining, signatures, and `TAIL` from the Ledger model while preserving the append-only event log and replayable runtime state. Uses password + salt/hash authentication (`CHANGE_PASS`) for users who prioritize convenience over cryptographic proof.

---

## 2. Repository Organization & Current Focus

- **Git branches:** `main`, `engine` (active development branch for Engine/API work), and `docs`.
- **Current priority:** `engine/` and `prototype/`.

| Path | Purpose | Current Relevance |
| :--- | :--- | :--- |
| `engine/` | Core C++20 Engine & Public API (`api/`, `common/`, `modes/`, `user.hpp`, `testRepx.cpp`) | **Active primary focus** |
| `prototype/` | Reference JSONC schemas (`L_entrySchema.jsonc`, `L_stateSchema.jsonc`, `S_entrySchema.jsonc`, `S_stateSchema.jsonc`, `canonicalStrings.jsonc`) | **Active design reference** |
| `docs/` | `dev-logs.md`, `flowcharts/`, `releases/`, `workflow/` | Active for `dev-logs.md` (Ledger prototype notes); older TUI docs |
| `packages/` | Local dependencies: `nlohmann/` (JSON, used by `engine/`) and `pdcurses/` (legacy, unused) | `nlohmann` active; `pdcurses` legacy |
| `src/tui/` | Pre-engine Windows Console/COM terminal UI (v0.1.0–v0.2.0) | **Decoupled from `engine/`; paused** until Engine/API is ready |
| `src/cli/`, `src/gui/` | `.gitkeep` placeholders for future interfaces | Future consumers of `engine/` |
| `README.md`, `STRUCTURE.md`, `Makefile` | Older project docs and TUI build config referencing `src/engine/`, `src/interfaces/tui/`, `repboard.json` | **Outdated**; intentionally left unupdated during Engine/API phase |
| `PLANS.md` | Planned Engine/API designs not yet implemented (e.g., table-driven permission system, export, crypto) | **Active planning reference** |

---

## 3. Current Development Stage & Implementation Status

RepX is in **Engine/API design and declaration**. Development proceeds incrementally: identify requirement → discuss & evaluate → establish decision → design interfaces → implement → validate & integrate.

| Area / Component | Status | Notes |
| :--- | :--- | :--- |
| Ledger & Standard JSONC schemas (`prototype/`) | **Designed** | Stabilized reference schemas for entries, runtime state, and canonical strings |
| Public API & Mode headers (`engine/api/`, `engine/common/`, `engine/modes/`) | **Declared only** | Header-only C++20 structs/classes; no `.cpp` implementations exist yet |
| `engine/testRepx.cpp` | **Sketch** | Non-compiling/unlinked usage sketch for `create` and `open` workflows |
| `engine/user.hpp` | **Obsolete draft** | Early `User` draft retained temporarily; superseded by `SB_User` and `LB_User` |
| Role & permission enforcement (`SB_User` / `LB_User` methods, policy tables) | **Commented placeholders** | `SB_User` / `LB_User` (`Owner`, `Admin`, `Subject`, `rename`) declared on `*Base`; permission rules not yet implemented |
| Entry serialization, replay, crypto, file I/O | **Not implemented** | No `.cpp` files in `engine/` |
| Report / leaderboard export (`leaderboard.md`, PDF, Excel, CSV, image) | **Planned** | Intended to live in `engine/` with customizable data export |
| `src/tui/` integration with `engine/` | **Not integrated** | `src/tui/` predates `engine/` and uses its own standalone structure |
| Automated tests | **None** | No test suite exists yet |

---

## 4. Engine / API Architectural Mind Map

### Visual Architecture

```mermaid
flowchart TD
    %% Public Entry Point
    RepX["RepX (engine/api/repx.hpp)"] -->|"owns"| Project["Project"]
    RepX -->|"owns"| Credential["Credential"]

    %% Context & Mode Dispatch
    Contexts["StandardContext::* / LedgerContext::*"] -->|"inherits"| Resolver["Resolver&lt;Standard | Ledger&gt;"]
    Project -.->|"DISPATCH_create / DISPATCH_open via Resolver"| StdMgr["Standard (Mode Manager)"]
    Project -.->|"DISPATCH_create / DISPATCH_open via Resolver"| LdgMgr["Ledger (Mode Manager)"]
    Credential -.->|"DISPATCH_create / DISPATCH_verify via Resolver"| StdMgr
    Credential -.->|"DISPATCH_create / DISPATCH_verify via Resolver"| LdgMgr

    %% Project Base Hierarchy & Ownership
    StdMgr -->|"creates / opens (friend)"| StdBase["StandardBase"]
    LdgMgr -->|"creates / opens (friend)"| LdgBase["LedgerBase"]

    StdBase -->|"inherits"| Base["Base"]
    LdgBase -->|"inherits"| Base

    StdBase -->|"owns"| SBAuth["SB_Auth"]
    StdBase -->|"owns"| SBInfo["SB_Info"]
    StdBase -->|"owns"| SBUpdate["SB_Update"]
    StdBase -->|"owns"| SBUser["SB_User (Owner, Admin, Subject)"]
    StdBase -->|"owns"| SBRuleset["SB_Ruleset"]
    StdBase -->|"owns"| SBDimension["SB_Dimension"]
    SBAuth -->|"ref: Base&"| Base
    SBInfo -->|"ref: Base&"| Base
    SBUpdate -->|"ref: Base&"| Base
    SBUser -->|"ref: Base&"| Base
    SBRuleset -->|"ref: Base&"| Base
    SBDimension -->|"ref: Base&"| Base

    LdgBase -->|"owns"| LBAuth["LB_Auth (holds ephemeral private_key)"]
    LdgBase -->|"owns"| LBInfo["LB_Info"]
    LdgBase -->|"owns"| LBUpdate["LB_Update"]
    LdgBase -->|"owns"| LBUser["LB_User (Owner, Admin, Subject)"]
    LdgBase -->|"owns"| LBRuleset["LB_Ruleset"]
    LdgBase -->|"owns"| LBDimension["LB_Dimension"]
    LBAuth -->|"ref: Base&"| Base
    LBInfo -->|"ref: Base&"| Base
    LBUpdate -->|"ref: Base&"| Base
    LBUser -->|"ref: Base&"| Base
    LBRuleset -->|"ref: Base&"| Base
    LBDimension -->|"ref: Base&"| Base

    %% Base -> Session & Entries
    Base -->|"owns (private)"| Session["Session"]
    Base -->|"owns (public)"| Entries["Entries"]
    Entries -->|"ref: Session&"| Session

    %% Session Internals
    Session -->|"owns"| Path["path (std::filesystem::path)"]
    Session -->|"owns"| History["history (nlohmann::json)"]
    Session -->|"owns"| Runtime["runtime (std::variant)"]

    Runtime -->|"variant"| StdRuntime["StandardRuntime"]
    Runtime -->|"variant"| LdgRuntime["LedgerRuntime"]

    StdRuntime -->|"buffers uncommitted"| StdEntry["StandardEntry::Variants"]
    LdgRuntime -->|"buffers uncommitted"| LdgEntry["LedgerEntry::Variants"]
```

### Architectural Explanation

1. **Public API Entry Point (`RepX`):**
   - `RepX` (`engine/api/repx.hpp`) is the single top-level facade, owning `Project project` and `Credential credential`.
2. **Compile-Time Mode Dispatch (`Resolver<T>`):**
   - `engine/common/resolver.hpp` defines `Resolver<T>` with `protected: using ModeClass = T;` and friends `Project` and `Credential`.
   - Every context struct in `StandardContext` and `LedgerContext` inherits from `Resolver<Standard>` or `Resolver<Ledger>`.
   - `Project` and `Credential` expose overloaded public methods for Standard and Ledger contexts and route them internally via private `DISPATCH_*` template methods.
   - `Project::detectMode(const path_t&)` inspects a `.repx` file to return `Mode::STANDARD` or `Mode::LEDGER` (using the unified `enum class Mode` in `engine/common/constants.hpp`).
3. **Mode Managers (`Standard` & `Ledger`):**
   - `Standard` (`engine/modes/standard/standard.hpp`) and `Ledger` (`engine/modes/ledger/ledger.hpp`) are internal mode managers friended by `RepX`, `Project`, and `Credential`.
   - Each contains private nested `Project` (`StandardProject` / `LedgerProject`) and `Credential` (`StandardCredential` / `LedgerCredential`) structs.
4. **Project Handle, Ownership & Copy/Move Semantics (`Base`, `StandardBase`, `LedgerBase`):**
   - `Base` (`engine/api/project_manager/base.hpp`) owns `private: Session session` and `public: Entries entries`, exposing `path()`, `history()`, and `runtime()` as `protected` accessors to derived classes.
   - `StandardBase` and `LedgerBase` expose public read-only `state()` (`const StandardRuntime&` / `const LedgerRuntime&`, unwrapping `Base::runtime()`'s `std::variant`) and `history()` (`const Session::History&`).
   - `Entries` (`engine/api/project_manager/components/entries.hpp`) holds `Session& session` and has a private constructor friended by `Base`.
   - **Critical invariant:** `Base` implements custom copy/move constructors and assignment operators so `entries` always remains bound to `this->session` rather than `other.session`. `StandardBase` and `LedgerBase` follow the same pattern for `auth` (`SB_Auth`/`LB_Auth`), `info` (`SB_Info`/`LB_Info`), `update` (`SB_Update`/`LB_Update`), and `user` (`SB_User`/`LB_User`), which hold `Base& base` (with `LedgerBase` also copying/moving `LB_Auth::private_key`).
   - `StandardBase` and `LedgerBase` have private default constructors friended by `Standard` and `Ledger` so callers can only obtain project handles through `Project::create` / `Project::open`.
5. **Session, Auth & State (`Session`, `SB_Auth`/`LB_Auth`, `*Runtime`, `*Entry`):**
   - `Session` (`engine/api/project_manager/components/session.hpp`) holds `path`, `history` (`Json`), and `runtime` (`std::variant<StandardRuntime, LedgerRuntime>`).
   - `SB_Auth` (`engine/modes/standard/project/sb_auth.hpp`) and `LB_Auth` (`engine/modes/ledger/project/lb_auth.hpp`) expose `authenticate()`, `unauthenticate()`, `isAuthenticated()`, and `getAuthUser()` as member objects on `StandardBase` and `LedgerBase`; `LB_Auth` also holds the ephemeral session `private_key` in memory for signing Ledger entries.
   - `StandardEntry` and `LedgerEntry` are non-instantiable (`= delete`) namespaces-as-classes containing entry structs. Each entry struct separates public user-input fields from `private: struct Internal` (fields populated by the engine: `id`, `timestamp`, `type`, `author`, and in Ledger mode `prevHash`, `hash`, `sig`), currently friended by `RepX`. `Mode` and mode-scoped `enum class` constants (`Role`, `Rank` A–E, `Polarity`, `Delta` `-1`/`+1`, `Magnitude` `-5..-1`/`1..5`, `Entry` — also aliased under `Constant::Standard` / `Constant::Ledger`) enforce valid values at compile time across both `*Entry` and `*Runtime` (`Meta::mode`, `SignersOBJ::role`, `RulesetsOBJ::polarity`, `DimensionsOBJ::polarity`, `SubjectsOBJ::rank`), alongside `std::optional` for nullable fields such as `Session::uid` and `RulesetsOBJ::lastUsedAt`.
6. **Role, Reputation & Lifecycle Operations (`SB_User`/`LB_User`, `StandardBase`/`LedgerBase`):**
   - `SB_User` (`engine/modes/standard/project/sb_user.hpp`) and `LB_User` (`engine/modes/ledger/project/lb_user.hpp`) expose `owner`, `admin`, `subject` (including `rep()` and `rate()` placeholders) and universal `rename()`.
   - `SB_Ruleset` (`sb_ruleset.hpp`) / `LB_Ruleset` (`lb_ruleset.hpp`) and `SB_Dimension` (`sb_dimension.hpp`) / `LB_Dimension` (`lb_dimension.hpp`) expose `create()`, `deactivate()`, and `reactivate()` placeholders on `StandardBase` and `LedgerBase`.
   - `StandardBase` and `LedgerBase` declare `archive()` and `unarchive()` placeholders directly on the mode base (rather than `Base` or `*Update`) so project archival stays mode-scoped and directly callable on an opened project.

---

## 5. Established Architectural Decisions

### Confirmed Decisions
- **Append-only `.repx` persistence & replay:** A `.repx` file on disk stores **strictly the append-only entry history** (JSON). Opening a project (`Project::open`) replays the entry history from genesis to reconstruct the in-memory `Runtime` state (`StandardRuntime` / `LedgerRuntime`).
- **Session staging & commit:** Uncommitted changes during an active session are staged in `Runtime::entries` (where `Entries::pop()` / `Entries::discard()` operate). On `Entries::save()`, staged entries are committed permanently to the project's on-disk history.
- **`TAIL` chain-locking (Ledger mode):** When saving a Ledger-mode session, a `TAIL` entry is appended at the end of the committed batch. Because `TAIL` is part of the hash/signature chain, silently deleting the last entry from the `.repx` file removes the expected `TAIL` terminator and exposes tampering.
- **Two-archive lifetime rule:** Projects support `ARCHIVE` and `UNARCHIVE` entries, tracked via `status.archived` (an array of archive entry IDs). A project may be archived **at most twice** in its lifetime: the first archive can be undone via `UNARCHIVE` (mistake recovery), but a second `ARCHIVE` permanently locks the project in an archived state with no further `UNARCHIVE` allowed.
- **Self-generated keys & public-key enrollment (Ledger mode):** Owners and admins generate their own keypairs (`Credential::create`); `GENESIS` and `ADMIN_ASSIGN` record only public keys (`pubKey`).
- **Partial object patching for updates:** `PROJECT_UPDATE` and `CONFIG_UPDATE` patch fields rather than replacing full state objects.
- **Mode-scoped project handles:** `StandardBase` and `LedgerBase` expose only the operations and metadata valid for their respective mode.
- **Mode-scoped authentication:** Authentication belongs to each mode (`SB_Auth` on `StandardBase`, `LB_Auth` on `LedgerBase`, with `LB_Auth` holding the ephemeral session signing key in memory), rather than `Base` / `Session`. `Entries` stays a mode-agnostic staging/persistence buffer gated by the mode layer (`*Auth` / `User`), so future modes without auth are not forced into an auth gate.
- **Ruleset-bound `REP` entries:** `REP` entries bind to a permanent Ruleset ID (`ruleID_t` / `rid`) and record `delta_t` (`-1` / `+1`); `Runtime` tracks `rulesets` alongside `positive`/`negative` action/history/stat splits and `active`/`dead` counts.
- **Dimensions (`RATE` & qualitative profiling):** Optional qualitative dimensions (`dimID_t`, `DIMENSION_CREATE`, `DIMENSION_DEACTIVATE`, `DIMENSION_REACTIVATE`, `RATE` with `Magnitude` `-5..-1`/`1..5` and `expiryAt` cooldowns configured in `GENESIS.settings.cooldown`) are tracked in `Runtime::dimensions`, `SubjectsOBJ::ratings` (`0.0` = unrated, eagerly initialized alongside `dimHist` on `DIMENSION_CREATE`/`SUBJECT_CREATE`), and `Session::cooldowns`, without affecting the numeric leaderboard.
- **Engine-owned customizable export:** Exporting reports/leaderboards (Markdown, PDF, Excel, CSV, image, etc.) with user-customizable data selection is a planned responsibility of `engine/`.

### Unresolved / Open Areas
- **Cryptographic library selection:** SHA-256 + Ed25519 (Ledger) and password hashing (Standard) are directionally settled, but final C++ library selection is deferred until implementation reaches that layer.
- **Project `Config` / `Settings` schema:** `ConfigUpdate::Config` and `Runtime::Meta::Settings` are intentionally empty placeholders; their fields will be decided later.
- **Internal access boundaries:** `friend` declarations (e.g., `RepX` friending `Internal` entry structs) are still evolving as implementation begins.
- **Cross-platform scope:** `src/tui/` uses Windows Console/COM APIs; whether `engine/` will enforce strict cross-platform standard C++20 (recommended) is not yet explicitly locked.

---

## 6. Development Philosophy & AI Working Guidelines

### Engineering Philosophy
- **Deliberate, incremental design:** Discuss requirements, evaluate trade-offs, and establish decisions before writing implementation code.
- **Explicitness & simplicity:** Prefer clear responsibilities, controlled public interfaces, and straightforward C++ over premature abstractions, extra layers, or speculative templates.
- **Challenge when warranted:** If a proposed design introduces coupling, ownership bugs, or architectural contradictions, explain the issue and alternatives clearly rather than agreeing automatically.
- **Distinguish status strictly:** Never describe declared, planned, or placeholder components as implemented or tested.

### Rules for Future AI Sessions
1. **Inspect before changing:** Read the relevant `engine/` headers and `prototype/` schemas before proposing or making edits.
2. **Respect scope:** An architectural discussion does not authorize code changes; only implement when explicitly asked.
3. **Preserve boundaries:** Do not modify `src/tui/`, `README.md`, `STRUCTURE.md`, or `Makefile` unless explicitly instructed.
4. **Maintain `AI.md`:** Update affected sections of this file *in place* whenever an architectural relationship, public API, design decision, or implementation milestone materially changes. Never append raw history or document unaccepted proposals as established decisions.