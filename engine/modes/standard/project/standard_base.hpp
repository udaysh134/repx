#pragma once

#include "base.hpp"

#include "sb_auth.hpp"
#include "sb_info.hpp"
#include "sb_update.hpp"
#include "sb_user.hpp"
#include "sb_ruleset.hpp"
#include "sb_dimension.hpp"


#define FRIEND_CLASSES_STANDARD_BASE \
    friend class Standard;


class Standard;

struct StandardBase : Base {
    public:
        const StandardRuntime& state() const;
        const Session::History& history() const;

        SB_Info info;
        SB_Update update;

        SB_Auth auth;
        SB_User user;
        SB_Ruleset ruleset;
        SB_Dimension dimension;

        // archive();
        // unarchive();


    private:
        FRIEND_CLASSES_STANDARD_BASE

        StandardBase() :
            Base(),
            info(*this),
            update(*this),
            auth(*this),
            user(*this),
            ruleset(*this),
            dimension(*this) {}

    public:
        StandardBase(const StandardBase& other) :
            Base(other),
            info(*this),
            update(*this),
            auth(*this),
            user(*this),
            ruleset(*this),
            dimension(*this) {}

        StandardBase(StandardBase&& other) :
            Base(static_cast<Base&&>(other)),
            info(*this),
            update(*this),
            auth(*this),
            user(*this),
            ruleset(*this),
            dimension(*this) {}

        StandardBase& operator=(const StandardBase& other) {
            if (this != &other) Base::operator=(other);
            return *this;
        }

        StandardBase& operator=(StandardBase&& other) {
            if (this != &other) Base::operator=(static_cast<Base&&>(other));
            return *this;
        }
};