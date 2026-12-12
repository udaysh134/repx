#pragma once


#define FRIEND_CLASSES_LB_DIMENSION \
    friend struct LedgerBase;


struct Base;
struct LedgerBase;

struct LB_Dimension {
    private:
        FRIEND_CLASSES_LB_DIMENSION
        Base& base;

    public:
        // create();
        // deactivate();
        // reactivate();

    private:
        explicit LB_Dimension(Base& owner) :
            base(owner) {}
};