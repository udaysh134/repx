#pragma once

#include <vector>
#include <string>
#include <optional>

#include "aliases.hpp"
#include "standard_entries.hpp"


struct StandardRuntime {
    struct Status {
        std::vector<entryID_t> archived;
    };

    struct Session {
        bool locked;
        std::optional<userID_t> uid;
    };

    struct Meta {
        std::string schema;
        std::string engine;
        Mode mode;
        struct Project {
            std::string name;
            std::string description;
        } project;
        struct Owner {
            userID_t uid;
            std::string name;
            struct Auth {
                salt_t salt;
                hash_t hash;
            } auth;
        } owner;
        struct Settings {
            // Empty, as the schema itself is not yet decided
        } settings;
        timeMS_t createdAt;
        timeMS_t modifiedAt;
    };

    struct SignersOBJ {
        userID_t uid;
        std::string name;
        struct Auth {
            std::string salt;
            std::string hash;
        } auth;
        StandardConstant::Role role;
        bool active;
        struct Actions {
            std::vector<entryID_t> sysActs;
            struct DatActs {
                std::vector<entryID_t> positive;
                std::vector<entryID_t> negative;
            } datActs;
            reps_t repsGiven;
        } actions;
        userID_t author;
        timeMS_t createdAt;
        timeMS_t modifiedAt;
    };

    struct RulesetsOBJ {
        ruleID_t rid;
        StandardConstant::Polarity polarity;
        std::string title;
        std::string description;
        bool active;
        std::vector<entryID_t> reference;
        userID_t author;
        timeMS_t createdAt;
        std::optional<timeMS_t> lastUsedAt;
    };

    struct SubjectsOBJ {
        userID_t uid;
        std::string name;
        struct Score {
            score_t current;
            score_t lowest;
            score_t highest;
        } score;
        StandardConstant::Rank rank;
        bool active;
        struct History {
            std::vector<entryID_t> sysHist;
            struct DatHist {
                std::vector<entryID_t> positive;
                std::vector<entryID_t> negative;
            } datHist;
        } history;
        userID_t author;
        timeMS_t createdAt;
        timeMS_t modifiedAt;
    };

    struct Stats {
        struct Users {
            struct Admins {
                count_t active;
                count_t dead;
            } admins;
            struct Subjects {
                count_t active;
                count_t dead;
            } subjects;
        } users;
        struct Rulesets {
            struct Positive {
                count_t active;
                count_t dead;
            } positive;
            struct Negative {
                count_t active;
                count_t dead;
            } negative;
        } rulesets;
        struct Entries {
            count_t sysEntries;
            struct DatEntries {
                count_t positive;
                count_t negative;
            } datEntries;
            count_t ownerEntries;
            count_t adminEntries;
        } entries;
        reps_t totalReps;
    };


    Status status;
    Session session;
    Meta meta;
    std::vector<SignersOBJ> signers;
    std::vector<RulesetsOBJ> rulesets;
    std::vector<SubjectsOBJ> subjects;
    Stats stats;
    std::vector<StandardEntry::Variants> entries;
};