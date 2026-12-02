#pragma once


#define FRIEND_CLASSES_LB_UPDATE \
    friend struct LedgerBase;


struct Base;
struct LedgerBase;

struct LB_Update {
    private:
        FRIEND_CLASSES_LB_UPDATE
        Base& base;

    public:
        // name();
        // description();

    private:
        explicit LB_Update(Base& owner) :
            base(owner) {}
};