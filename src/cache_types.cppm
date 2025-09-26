export module cache:types;

import std;

export using cache_key_t = std::uint64_t;
export inline constexpr cache_key_t KEY_INF = (std::numeric_limits<cache_key_t>::max)();
