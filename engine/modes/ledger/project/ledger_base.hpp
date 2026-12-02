#pragma once

#include "base.hpp"

#include "lb_info.hpp"
#include "lb_update.hpp"


struct LedgerBase : Base {
    public:
        LB_Info info;
        LB_Update update;

        
    public:
        LedgerBase() :
            Base(),
            info(*this),
            update(*this) {}

        LedgerBase(const LedgerBase& other) :
            Base(other),
            info(*this),
            update(*this) {}

        LedgerBase(LedgerBase&& other) :
            Base(static_cast<Base&&>(other)),
            info(*this),
            update(*this) {}

        LedgerBase& operator=(const LedgerBase& other) {
            if (this != &other) Base::operator=(other);
            return *this;
        }

        LedgerBase& operator=(LedgerBase&& other) {
            if (this != &other) Base::operator=(static_cast<Base&&>(other));
            return *this;
        }
};