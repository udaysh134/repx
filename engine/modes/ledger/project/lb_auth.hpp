#pragma once

#include <optional>
#include <utility>

#include "aliases.hpp"
#include "ledger_contexts.hpp"


#define FRIEND_CLASSES_LB_AUTH \
    friend struct LedgerBase;


namespace Context {
    namespace Ledger = ::LedgerContext;
}


struct Base;
struct LedgerBase;

struct LB_Auth {
    private:
        FRIEND_CLASSES_LB_AUTH
        Base& base;
        std::optional<keyPair_t> private_key;

    public:
        void authenticate(const Context::Ledger::Session_Authenticate& ctx);
        void unauthenticate();

        bool isAuthenticated() const;
        std::optional<userID_t> getAuthUser() const;

    private:
        explicit LB_Auth(Base& owner) :
            base(owner) {}

        LB_Auth(Base& owner, std::optional<keyPair_t> key) :
            base(owner),
            private_key(std::move(key)) {}
};