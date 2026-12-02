#pragma once

#include "session.hpp"


#define FRIEND_CLASSES_ENTRIES \
    friend struct Base;


struct Base;

struct Entries {
    private:
        FRIEND_CLASSES_ENTRIES
        Session& session;

    public:
        // append();
        // pop();
        // save();
        // discard();

    private:
        explicit Entries(Session& owner) :
            session(owner) {}
};