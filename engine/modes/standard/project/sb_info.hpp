#pragma once


#define FRIEND_CLASSES_SB_INFO \
    friend struct StandardBase;


struct Base;
struct StandardBase;

struct SB_Info {
    private:
        FRIEND_CLASSES_SB_INFO
        Base& base;

    public:
        // name();
        // description();
        // owner();
        // mode();

    private:
        explicit SB_Info(Base& owner) :
            base(owner) {}
};