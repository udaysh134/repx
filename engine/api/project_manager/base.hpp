#pragma once

#include "entries.hpp"
#include "session.hpp"


struct Base {
    private:
        Session session;
        
    public:
        Entries entries;

        Base() :
            session(),
            entries(session) {}

        const Session::Path& path() const;
        const Session::History& history() const;
        const Session::Runtime& runtime() const;
        Session::Auth& auth() const;

    protected:
        virtual ~Base() = default;
};