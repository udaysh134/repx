#pragma once

#include <string>
#include <variant>
#include <optional>

#include "aliases.hpp"
#include "ledger_constants.hpp"


#define FRIEND_CLASSES_LEDGER_ENTRY \
    friend class RepX; \
    friend struct LedgerRuntime;


class RepX;
struct LedgerRuntime;
enum class Mode;

class LedgerEntry final {
    LedgerEntry() = delete;

    private:
        FRIEND_CLASSES_LEDGER_ENTRY

        struct Genesis {
            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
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
                        keyPair_t _03_pubKey;
                    } _08_owner;
                    struct Settings {
                        timeMS_t _01_cooldown;
                    } _09_settings;
                    hash_t _10_prevHash;
                    hash_t _11_hash;
                    sig_t _12_sig;
                };
        };

        struct Tail {
            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_author;
                    hash_t _05_prevHash;
                    hash_t _06_hash;
                    sig_t _07_sig;
                };
        };

        
    public:
        struct SubjectCreate {
            public:
                std::string _01_name;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_uid;
                    std::string _05_name;
                    std::optional<std::string> _06_reason;
                    userID_t _07_author;
                    hash_t _08_prevHash;
                    hash_t _09_hash;
                    sig_t _10_sig;
                };
        };

        struct SubjectDeactivate {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct SubjectReactivate {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct RulesetCreate {
            public:
                LedgerConstant::Polarity _01_polarity;
                std::string _02_title;
                std::string _03_description;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    ruleID_t _04_rid;
                    LedgerConstant::Polarity _05_polarity;
                    std::string _06_title;
                    std::string _07_description;
                    userID_t _08_author;
                    hash_t _09_prevHash;
                    hash_t _10_hash;
                    sig_t _11_sig;
                };
        };

        struct RulesetDeactivate {
            public:
                ruleID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    ruleID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct RulesetReactivate {
            public:
                ruleID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    ruleID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct DimensionCreate {
            public:
                LedgerConstant::Polarity _01_polarity;
                std::string _02_title;
                std::string _03_description;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    dimID_t _04_did;
                    LedgerConstant::Polarity _05_polarity;
                    std::string _06_title;
                    std::string _07_description;
                    userID_t _08_author;
                    hash_t _09_prevHash;
                    hash_t _10_hash;
                    sig_t _11_sig;
                };
        };

        struct DimensionDeactivate {
            public:
                dimID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    dimID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct DimensionReactivate {
            public:
                dimID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    dimID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct Rep {
            public:
                userID_t _01_target;
                ruleID_t _02_rid;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    ruleID_t _05_rid;
                    LedgerConstant::Delta _06_delta;
                    std::optional<std::string> _07_reason;
                    userID_t _08_author;
                    hash_t _09_prevHash;
                    hash_t _10_hash;
                    sig_t _11_sig;
                };
        };

        struct Rate {
            public:
                userID_t _01_target;
                dimID_t _02_did;
                LedgerConstant::Magnitude _03_magnitude;
                std::optional<std::string> _04_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    dimID_t _05_did;
                    LedgerConstant::Magnitude _06_magnitude;
                    std::optional<std::string> _07_reason;
                    userID_t _08_author;
                    timeMS_t _09_expiryAt;
                    hash_t _10_prevHash;
                    hash_t _11_hash;
                    sig_t _12_sig;
                };
        };

        struct AdminAssign {
            public:
                std::string _01_name;
                keyPair_t _02_pubKey;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    struct Admin {
                        userID_t _01_uid;
                        std::string _02_name;
                        keyPair_t _03_pubKey;
                    } _04_admin;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct AdminRevoke {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct AdminRestore {
            public:
                userID_t _01_target;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct UserRename {
            public:
                userID_t _01_target;
                std::string _02_name;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    std::string _05_name;
                    std::optional<std::string> _06_reason;
                    userID_t _07_author;
                    hash_t _08_prevHash;
                    hash_t _09_hash;
                    sig_t _10_sig;
                };
        };

        struct RotateKey {
            public:
                userID_t _01_target;
                keyPair_t _02_key;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    userID_t _04_target;
                    keyPair_t _05_key;
                    std::optional<std::string> _06_reason;
                    userID_t _07_author;
                    hash_t _08_prevHash;
                    hash_t _09_hash;
                    sig_t _10_sig;
                };
        };

        struct ProjectUpdate {
            public:
                std::optional<std::string> _01_name;
                std::optional<std::string> _02_description;
                std::optional<std::string> _03_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    struct Project {
                        std::optional<std::string> _01_name;
                        std::optional<std::string> _02_description;
                    } _04_project;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct ConfigUpdate {
            public:
                struct Config {
                    // Empty intentionally, data fields unknown
                } _01_config;
                std::optional<std::string> _02_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    struct Config {
                        // Empty intentionally, data fields unknown
                    } _04_config;
                    std::optional<std::string> _05_reason;
                    userID_t _06_author;
                    hash_t _07_prevHash;
                    hash_t _08_hash;
                    sig_t _09_sig;
                };
        };

        struct Archive {
            public:
                std::optional<std::string> _01_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    std::optional<std::string> _04_reason;
                    userID_t _05_author;
                    hash_t _06_prevHash;
                    hash_t _07_hash;
                    sig_t _08_sig;
                };
        };

        struct Unarchive {
            public:
                std::optional<std::string> _01_reason;

            private:
                FRIEND_CLASSES_LEDGER_ENTRY

                struct Internal {
                    entryID_t _01_id;
                    timeMS_t _02_timestamp;
                    LedgerConstant::Entry _03_type;
                    std::optional<std::string> _04_reason;
                    userID_t _05_author;
                    hash_t _06_prevHash;
                    hash_t _07_hash;
                    sig_t _08_sig;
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
            RotateKey,
            ProjectUpdate,
            ConfigUpdate,
            Tail,
            Archive,
            Unarchive
        >;
};