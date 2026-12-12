#pragma once

#include "base.hpp"

#include "lb_auth.hpp"
#include "lb_info.hpp"
#include "lb_update.hpp"
#include "lb_user.hpp"
#include "lb_ruleset.hpp"
#include "lb_dimension.hpp"


#define FRIEND_CLASSES_LEDGER_BASE \
    friend class Ledger;


class Ledger;

struct LedgerBase : Base {
    public:
        const LedgerRuntime& state() const;
        const Session::History& history() const;

        LB_Info info;
        LB_Update update;

        LB_Auth auth;
        LB_User user;
        LB_Ruleset ruleset;
        LB_Dimension dimension;

        // archive();
        // unarchive();

        
    private:
        FRIEND_CLASSES_LEDGER_BASE

        LedgerBase() :
            Base(),
            info(*this),
            update(*this),
            auth(*this),
            user(*this),
            ruleset(*this),
            dimension(*this) {}

    public:
        LedgerBase(const LedgerBase& other) :
            Base(other),
            info(*this),
            update(*this),
            auth(*this, other.auth.private_key),
            user(*this),
            ruleset(*this),
            dimension(*this) {}

        LedgerBase(LedgerBase&& other) :
            Base(static_cast<Base&&>(other)),
            info(*this),
            update(*this),
            auth(*this, std::move(other.auth.private_key)),
            user(*this),
            ruleset(*this),
            dimension(*this) {}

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