#pragma once


#define FRIEND_CLASSES_LB_RULESET \
    friend struct LedgerBase;


struct Base;
struct LedgerBase;

struct LB_Ruleset {
    private:
        FRIEND_CLASSES_LB_RULESET
        Base& base;

    public:
        // create();
        // deactivate();
        // reactivate();

    private:
        explicit LB_Ruleset(Base& owner) :
            base(owner) {}
};