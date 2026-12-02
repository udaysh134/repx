#pragma once


#define FRIEND_CLASSES_LBUPDATE \
    friend struct LedgerBase;


struct Base;
struct LedgerBase;

struct LB_Update {
    private:
        FRIEND_CLASSES_LBUPDATE
        Base& base;

    public:
        // name();
        // description();

    private:
        explicit LB_Update(Base& owner) :
            base(owner) {}
};