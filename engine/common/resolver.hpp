#pragma once


#define FRIEND_CLASSES_RESOLVER \
    friend class Project; \
    friend class Credential; \
    friend struct Session;


class Project;
class Credential;
struct Session;


template <typename T>
struct Resolver {
    protected:
        using ModeClass = T;
        
        FRIEND_CLASSES_RESOLVER
};