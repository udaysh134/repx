#pragma once


#define FRIEND_CLASSES_LB_INFO \
    friend struct LedgerBase;


struct Base;
struct LedgerBase;

struct LB_Info {
    private:
        FRIEND_CLASSES_LB_INFO
        Base& base;

    public:
        // name();
        // description();
        // owner();
        // mode();

    private:
        explicit LB_Info(Base& owner) :
            base(owner) {}
};