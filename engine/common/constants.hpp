#pragma once

#include "standard_constants.hpp"
#include "ledger_constants.hpp"

#include "standard_contexts.hpp"
#include "ledger_contexts.hpp"

#include "standard_entries.hpp"
#include "ledger_entries.hpp"


enum class Mode {
    STANDARD,
    LEDGER
};


namespace Constant {
    namespace Standard = ::StandardConstant;
    namespace Ledger = ::LedgerConstant;
}

namespace Context {
    namespace Standard = ::StandardContext;
    namespace Ledger = ::LedgerContext;
}

namespace Entry {
    using Standard = ::StandardEntry;
    using Ledger = ::LedgerEntry;
}