#pragma once

#include "base.hpp"

#include "sb_info.hpp"
#include "sb_update.hpp"


struct StandardBase : Base {
    public:
        SB_Info info;
        SB_Update update;


    public:
        StandardBase() :
            Base(),
            info(*this),
            update(*this) {}

        StandardBase(const StandardBase& other) :
            Base(other),
            info(*this),
            update(*this) {}

        StandardBase(StandardBase&& other) :
            Base(static_cast<Base&&>(other)),
            info(*this),
            update(*this) {}

        StandardBase& operator=(const StandardBase& other) {
            if (this != &other) Base::operator=(other);
            return *this;
        }

        StandardBase& operator=(StandardBase&& other) {
            if (this != &other) Base::operator=(static_cast<Base&&>(other));
            return *this;
        }
};