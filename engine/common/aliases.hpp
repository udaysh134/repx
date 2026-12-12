#pragma once

#include <cstdint>
#include <string>
#include <filesystem>


using entryID_t = std::uint32_t;
using userID_t = std::uint32_t;
using ruleID_t = std::uint32_t;
using dimID_t = std::uint32_t;

using count_t = std::uint32_t;
using timeMS_t = std::uint64_t;

using delta_t = std::int8_t;
using magnitude_t = std::int8_t;
using score_t = std::int64_t;
using reps_t = std::int64_t;
using rating_t = double;

// --------

using keyPair_t = std::string;

using salt_t = std::string;
using hash_t = std::string;
using sig_t = std::string;

// --------

using path_t = std::filesystem::path;