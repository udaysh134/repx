#pragma once


#define FRIEND_CLASSES_SB_DIMENSION \
    friend struct StandardBase;


struct Base;
struct StandardBase;

struct SB_Dimension {
    private:
        FRIEND_CLASSES_SB_DIMENSION
        Base& base;

    public:
        // create();
        // deactivate();
        // reactivate();

    private:
        explicit SB_Dimension(Base& owner) :
            base(owner) {}
};