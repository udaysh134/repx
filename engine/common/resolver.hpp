#pragma once


#define FRIEND_CLASSES_RESOLVER \
    friend class Project; \
    friend class Credential;


class Project;
class Credential;


template <typename T>
struct Resolver {
    protected:
        using ModeClass = T;
        
        FRIEND_CLASSES_RESOLVER
};