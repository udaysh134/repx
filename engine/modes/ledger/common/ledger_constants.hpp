#pragma once

#include <string_view>


namespace LedgerConstant {
    inline constexpr std::string_view SCHEMA = "1";

    enum class Role { OWNER, ADMIN };
    enum class Rank { A, B, C, D, E };
    enum class Polarity { POSITIVE, NEGATIVE };

    enum class Entry {
        GENESIS,
        SUBJECT_CREATE,
        SUBJECT_DEACTIVATE,
        SUBJECT_REACTIVATE,
        RULESET_CREATE,
        RULESET_DEACTIVATE,
        RULESET_REACTIVATE,
        DIMENSION_CREATE,
        DIMENSION_DEACTIVATE,
        DIMENSION_REACTIVATE,
        REP,
        RATE,
        ADMIN_ASSIGN,
        ADMIN_REVOKE,
        ADMIN_RESTORE,
        USER_RENAME,
        ROTATE_KEY,
        PROJECT_UPDATE,
        CONFIG_UPDATE,
        TAIL,
        ARCHIVE,
        UNARCHIVE
    };
}