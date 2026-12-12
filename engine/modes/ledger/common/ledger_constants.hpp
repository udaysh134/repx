#pragma once

#include <string_view>
#include <cstdint>


namespace LedgerConstant {
    inline constexpr std::string_view SCHEMA = "1";

    enum class Role { OWNER, ADMIN };
    enum class Rank { A, B, C, D, E };
    enum class Polarity { POSITIVE, NEGATIVE };

    enum class Delta : std::int8_t {
        NEGATIVE = -1,
        POSITIVE =  1
    };

    enum class Magnitude : std::int8_t {
        NEG_5 = -5,
        NEG_4 = -4,
        NEG_3 = -3,
        NEG_2 = -2,
        NEG_1 = -1,
        POS_1 =  1,
        POS_2 =  2,
        POS_3 =  3,
        POS_4 =  4,
        POS_5 =  5
    };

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