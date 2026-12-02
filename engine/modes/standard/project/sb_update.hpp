#pragma once


#define FRIEND_CLASSES_SBUPDATE \
    friend struct StandardBase;


struct Base;
struct StandardBase;

struct SB_Update {
    private:
        FRIEND_CLASSES_SBUPDATE
        Base& base;

    public:
        // name();
        // description();

    private:
        explicit SB_Update(Base& owner) :
            base(owner) {}
};