#pragma once

#include <string_view>

#include "standard_contexts.hpp"
#include "ledger_contexts.hpp"

#include "standard_entries.hpp"
#include "ledger_entries.hpp"


enum class ModeID {
    STANDARD,
    LEDGER
};

using Mode = ::ModeID;


namespace ModeName {
    inline constexpr std::string_view Standard = "standard";
    inline constexpr std::string_view Ledger = "ledger";
}


namespace Context {
    namespace Standard = ::StandardContext;
    namespace Ledger = ::LedgerContext;
}


namespace Entry {
    using Standard = ::StandardEntry;
    using Ledger = ::LedgerEntry;
}