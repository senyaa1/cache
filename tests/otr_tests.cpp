#include <gtest/gtest.h>

import cache;
import std;

TEST(OTRCache, EmptyStream)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(OTRCache, ZeroCapacity)
{
	std::size_t cache_sz = 0;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 1, 2, 3};
	EXPECT_THROW(OTRCache(input_arr, cache_sz), std::logic_error);
}

TEST(OTRCache, AllUniqueLargeCapacity)
{
	std::size_t cache_sz = 10;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 4, 5};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(OTRCache, AllSameCap1)
{
	std::size_t cache_sz = 1;
	std::vector<cache_key_t> input_arr = {7, 7, 7, 7, 7};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(4, result);
}

TEST(OTRCache, AllSameCap3)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {7, 7, 7, 7, 7};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(4, result);
}

TEST(OTRCache, AlternatingCap1)
{
	std::size_t cache_sz = 1;
	std::vector<cache_key_t> input_arr = {1, 2, 1, 2, 1, 2};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(OTRCache, SimpleRepeatingCap2)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 1, 2, 3};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(2, result);
}

TEST(OTRCache, FarsightednessCap2)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 2, 1, 3};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(2, result);
}

TEST(OTRCache, BeladyShowcaseCap3)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(5, result);
}

TEST(OTRCache, HeavierMixCap2)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {2, 1, 2, 3, 2, 1, 4, 2, 1, 3, 2, 4};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(4, result);
}

TEST(OTRCache, CapacityGeUnique)
{
	std::size_t cache_sz = 5;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 2, 1, 3, 2, 1};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(5, result);
}

TEST(OTRCache, NoRepeatsSmallCapacity)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {10, 20, 30, 40, 50};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(OTRCache, ZeroCapacityWithRepeats)
{
	std::size_t cache_sz = 0;
	std::vector<cache_key_t> input_arr = {5, 5, 5};
	EXPECT_THROW(OTRCache(input_arr, cache_sz), std::logic_error);
}

TEST(OTRCache, SingleItemCap1)
{
	std::size_t cache_sz = 1;
	std::vector<cache_key_t> input_arr = {5, 5, 5};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(2, result);
}

TEST(OTRCache, TiebreakCheckCap2)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {1, 2, 1, 3, 2, 3};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(3, result);
}

TEST(OTRCache, LongMixedWorkloadCap3)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 2, 4, 1, 5, 2, 1, 2, 3, 4, 5, 2, 1, 6, 2, 7, 2, 1, 2};
	auto cache = OTRCache(input_arr, cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(11, result);
}
