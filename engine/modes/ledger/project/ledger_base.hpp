#pragma once

#include "base.hpp"

#include "lb_auth.hpp"
#include "lb_info.hpp"
#include "lb_update.hpp"


#define FRIEND_CLASSES_LEDGER_BASE \
    friend class Ledger;


class Ledger;

struct LedgerBase : Base {
    public:
        LB_Auth auth;
        
        LB_Info info;
        LB_Update update;

        
    private:
        FRIEND_CLASSES_LEDGER_BASE

        LedgerBase() :
            Base(),
            auth(*this),
            info(*this),
            update(*this) {}

    public:
        LedgerBase(const LedgerBase& other) :
            Base(other),
            auth(*this, other.auth.private_key),
            info(*this),
            update(*this) {}

        LedgerBase(LedgerBase&& other) :
            Base(static_cast<Base&&>(other)),
            auth(*this, std::move(other.auth.private_key)),
            info(*this),
            update(*this) {}

        LedgerBase& operator=(const LedgerBase& other) {
            if (this != &other) {
                Base::operator=(other);
                auth.private_key = other.auth.private_key;
            }
            return *this;
        }

        LedgerBase& operator=(LedgerBase&& other) {
            if (this != &other) {
                Base::operator=(static_cast<Base&&>(other));
                auth.private_key = std::move(other.auth.private_key);
            }
            return *this;
        }
};