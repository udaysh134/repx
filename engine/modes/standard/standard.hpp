#pragma once

#include <string>

#include "aliases.hpp"

#include "standard_base.hpp"
#include "standard_constants.hpp"
#include "standard_contexts.hpp"
#include "standard_entries.hpp"
#include "standard_runtime.hpp"


#define FRIEND_CLASSES_STANDARD \
    friend class RepX; \
    friend class Project; \
    friend class Credential;

namespace Context {
    namespace Standard = ::StandardContext;
}


class RepX;
class Project;
class Credential;

class Standard {
    private:
        struct StandardProject {
            StandardBase create(const Context::Standard::Project_Create& ctx);
            StandardBase open(const path_t& path);
        };

        struct StandardCredential {
            struct Data {
                std::string password;
                salt_t salt;
                hash_t hash;
            };
        
            Data create(const Context::Standard::Credential_Create& ctx);
            bool verify(const Context::Standard::Credential_Verify& ctx);
        };

    private:
        StandardProject project;
        StandardCredential credential;

        FRIEND_CLASSES_STANDARD
};