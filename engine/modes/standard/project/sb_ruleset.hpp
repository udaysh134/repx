#pragma once


#define FRIEND_CLASSES_SB_RULESET \
    friend struct StandardBase;


struct Base;
struct StandardBase;

struct SB_Ruleset {
    private:
        FRIEND_CLASSES_SB_RULESET
        Base& base;

    public:
        // create();
        // deactivate();
        // reactivate();

    private:
        explicit SB_Ruleset(Base& owner) :
            base(owner) {}
};