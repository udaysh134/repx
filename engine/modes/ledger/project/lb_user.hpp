#pragma once


#define FRIEND_CLASSES_LB_USER \
    friend struct LedgerBase;


struct Base;
struct LedgerBase;

struct LB_User {
    private:
        FRIEND_CLASSES_LB_USER
        Base& base;

    private:
        struct Owner {
            private:
                friend struct LB_User;
                Base& base;

            public:
                // transfer();
                // update_cred();

            private:
                explicit Owner(Base& owner) :
                    base(owner) {}
        };

        struct Admin {
            private:
                friend struct LB_User;
                Base& base;

            public:
                // assign();
                // revoke();
                // restore();
                // update_cred();

            private:
                explicit Admin(Base& owner) :
                    base(owner) {}
        };

        struct Subject {
            private:
                friend struct LB_User;
                Base& base;

            public:
                // create();
                // deactivate();
                // reactivate();
                // rep();
                // rate();

            private:
                explicit Subject(Base& owner) :
                    base(owner) {}
        };

    public:
        Owner owner;
        Admin admin;
        Subject subject;

        // rename();

    private:
        explicit LB_User(Base& owner) :
            base(owner),
            owner(owner),
            admin(owner),
            subject(owner) {}
};