#pragma once

#include <utility>

#include "entries.hpp"
#include "session.hpp"


struct Base {
    private:
        Session session;

    public:
        Entries entries;
        const Session::Auth& auth() const;

    protected:
        Session::Auth& auth();
        
        const Session::Path& path() const;
        const Session::History& history() const;

        const Session::Runtime& runtime() const;
        Session::Runtime& runtime();

    protected:
        Base() :
            session(),
            entries(session) {}

        Base(const Base& other) :
            session(other.session),
            entries(session) {}

        Base(Base&& other) :
            session(std::move(other.session)),
            entries(session) {}

        Base& operator=(const Base& other) {
            if (this != &other) session = other.session;
            return *this;
        }

        Base& operator=(Base&& other) {
            if (this != &other) session = std::move(other.session);
            return *this;
        }

        virtual ~Base() = default;
};