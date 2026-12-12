#pragma once

#include <string>
#include <variant>
#include <optional>

#include "aliases.hpp"
#include "standard_constants.hpp"


#define FRIEND_CLASSES_STANDARD_ENTRY \
    friend class RepX; \
    friend struct StandardRuntime;


class RepX;
struct StandardRuntime;
enum class Mode;

class StandardEntry final {
    StandardEntry() = delete;

    private:
        FRIEND_CLASSES_STANDARD_ENTRY

        struct Genesis {
            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    std::string _04_schema;
                    std::string _05_engine;
                    Mode _06_mode;
                    struct Project {
                        std::string _01_name;
                        std::string _02_description;
                    } _07_project;
                    struct Owner {
                        userID_t _01_uid;
                        std::string _02_name;
                        struct Auth {
                            salt_t _01_salt;
                            hash_t _02_hash;
                        } _03_auth;
                    } _08_owner;
                    struct Settings {
                        timeMS_t _01_cooldown;
                    } _09_settings;
                };
        };

    
    public:
        struct SubjectCreate {
            public:
                std::string _01_name;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_uid;
                    std::string _05_name;
                    std::optional<std::string> _06_reason;
                    userID_t _07_author;
                };
        };

        struct SubjectDeactivate {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct SubjectReactivate {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct RulesetCreate {
            public:
                StandardConstant::Polarity _01_polarity;
                std::string _02_title;
                std::string _03_description;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    ruleID_t _04_rid;
                    StandardConstant::Polarity _05_polarity;
                    std::string _06_title;
                    std::string _07_description;
                    userID_t _08_author;
                };
        };

        struct RulesetDeactivate {
            public:
                ruleID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    ruleID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct RulesetReactivate {
            public:
                ruleID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    ruleID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct DimensionCreate {
            public:
                StandardConstant::Polarity _01_polarity;
                std::string _02_title;
                std::string _03_description;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    dimID_t _04_did;
                    StandardConstant::Polarity _05_polarity;
                    std::string _06_title;
                    std::string _07_description;
                    userID_t _08_author;
                };
        };

        struct DimensionDeactivate {
            public:
                dimID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    dimID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct DimensionReactivate {
            public:
                dimID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    dimID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct Rep {
            public:
                userID_t _01_target;
                ruleID_t _02_rid;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    ruleID_t _05_rid;
                    StandardConstant::Delta _06_delta;
                    std::optional<std::string> _07_reason;
                    userID_t _08_author;
                };
        };

        struct Rate {
            public:
                userID_t _01_target;
                dimID_t _02_did;
                StandardConstant::Magnitude _03_magnitude;
                std::optional<std::string> _04_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    dimID_t _05_did;
                    StandardConstant::Magnitude _06_magnitude;
                    std::optional<std::string> _07_reason;
                    userID_t _08_author;
                    timeMS_t _09_expiryAt;
                };
        };

        struct AdminAssign {
            public:
                std::string _01_name;
                salt_t _02_salt;
                hash_t _03_hash;
                std::optional<std::string> _04_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    struct Admin {
                        userID_t _01_uid;
                        std::string _02_name;
                        struct Auth {
                            salt_t _01_salt;
                            hash_t _02_hash;
                        } _03_auth;
                    } _04_admin;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct AdminRevoke {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct AdminRestore {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct UserRename {
            public:
                userID_t _01_target;
                std::string _02_name;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    std::string _05_name;
                    std::optional<std::string> _06_reason;
                    userID_t _07_author;
                };
        };

        struct ChangePass {
            public:
                userID_t _01_target;
                salt_t _02_salt;
                hash_t _03_hash;
                std::optional<std::string> _04_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    userID_t _04_target;
                    struct Auth {
                        salt_t _01_salt;
                        hash_t _02_hash;
                    } _05_auth;
                    std::optional<std::string> _06_reason;
                    userID_t _07_author;
                };
        };

        struct ProjectUpdate {
            public:
                std::optional<std::string> _01_name;
                std::optional<std::string> _02_description;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    struct Project {
                        std::optional<std::string> _01_name;
                        std::optional<std::string> _02_description;
                    } _04_project;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct ConfigUpdate {
            public:
                struct Config {
                    // Empty intentionally, data fields unknown
                } _01_config;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    struct Config {
                        // Empty intentionally, data fields unknown
                    } _04_config;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                };
        };

        struct Archive {
            public:
                std::optional<std::string> _01_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    std::optional<std::string> _04_reason;
                    userID_t _05_author;
                };
        };

        struct Unarchive {
            public:
                std::optional<std::string> _01_reason;

            private:
                FRIEND_CLASSES_STANDARD_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    StandardConstant::Entry _03_type;
                    std::optional<std::string> _04_reason;
                    userID_t _05_author;
                };
        };


    private:
        using Variants = std::variant<
            Genesis,
            SubjectCreate,
            SubjectDeactivate,
            SubjectReactivate,
            RulesetCreate,
            RulesetDeactivate,
            RulesetReactivate,
            DimensionCreate,
            DimensionDeactivate,
            DimensionReactivate,
            Rep,
            Rate,
            AdminAssign,
            AdminRevoke,
            AdminRestore,
            UserRename,
            ChangePass,
            ProjectUpdate,
            ConfigUpdate,
            Archive,
            Unarchive
        >;
};