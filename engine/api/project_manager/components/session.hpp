#pragma once

#include <filesystem>
#include <variant>

#include "extlibs.hpp"

#include "standard_runtime.hpp"
#include "ledger_runtime.hpp"


#define FRIEND_CLASSES_SESSION \
    friend struct Base; \
    friend struct Entries;


struct Base;
struct Entries;

struct Session {
    public:
        using Path = std::filesystem::path;
        using History = Json;
        using Runtime = std::variant<
            StandardRuntime,
            LedgerRuntime
        >;
        

    private:
        Path path;
        History history;
        Runtime runtime;

        FRIEND_CLASSES_SESSION
};