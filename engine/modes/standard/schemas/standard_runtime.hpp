#pragma once

#include <vector>
#include <string>
#include <optional>
#include <unordered_map>

#include "aliases.hpp"
#include "standard_entries.hpp"


struct StandardRuntime {
    struct Status {
        std::vector<entryID_t> archived;
    };

    struct Session {
        struct Auth {
            bool locked;
            std::optional<userID_t> uid;
        } auth;
        struct Cooldowns {
            std::unordered_map<userID_t, timeMS_t> signers;
            std::unordered_map<userID_t, std::unordered_map<dimID_t, timeMS_t>> subjects;
        } cooldowns;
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
            timeMS_t cooldown;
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
            struct RepActs {
                std::vector<entryID_t> positive;
                std::vector<entryID_t> negative;
            } repActs;
            struct DimActs {
                std::vector<entryID_t> positive;
                std::vector<entryID_t> negative;
            } dimActs;
            reps_t repsGiven;
            count_t ratingsGiven;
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

    struct DimensionsOBJ {
        dimID_t did;
        StandardConstant::Polarity polarity;
        std::string title;
        std::string description;
        bool active;
        userID_t author;
        timeMS_t createdAt;
        std::optional<timeMS_t> lastUsedAt;
    };

    struct SubjectsOBJ {
        userID_t uid;
        std::string name;
        struct Reps {
            score_t current;
            score_t lowest;
            score_t highest;
        } reps;
        std::unordered_map<dimID_t, rating_t> ratings;
        StandardConstant::Rank rank;
        bool active;
        struct History {
            std::vector<entryID_t> sysHist;
            struct RepHist {
                std::vector<entryID_t> positive;
                std::vector<entryID_t> negative;
            } repHist;
            struct DimHist {
                std::unordered_map<dimID_t, std::vector<entryID_t>> positive;
                std::unordered_map<dimID_t, std::vector<entryID_t>> negative;
            } dimHist;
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
        struct Dimensions {
            struct Positive {
                count_t active;
                count_t dead;
            } positive;
            struct Negative {
                count_t active;
                count_t dead;
            } negative;
        } dimensions;
        struct Entries {
            count_t sysEntries;
            struct RepEntries {
                count_t positive;
                count_t negative;
            } repEntries;
            struct DimEntries {
                count_t positive;
                count_t negative;
            } dimEntries;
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
    std::vector<DimensionsOBJ> dimensions;
    std::vector<SubjectsOBJ> subjects;
    Stats stats;
    std::vector<StandardEntry::Variants> entries;
};