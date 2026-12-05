#pragma once

#include <optional>

#include "aliases.hpp"
#include "standard_contexts.hpp"


#define FRIEND_CLASSES_SB_AUTH \
    friend struct StandardBase;


namespace Context {
    namespace Standard = ::StandardContext;
}


struct Base;
struct StandardBase;

struct SB_Auth {
    private:
        FRIEND_CLASSES_SB_AUTH
        Base& base;

    public:
        void authenticate(const Context::Standard::Session_Authenticate& ctx);
        void unauthenticate();

        bool isAuthenticated() const;
        std::optional<userID_t> getAuthUser() const;

    private:
        explicit SB_Auth(Base& owner) :
            base(owner) {}
};