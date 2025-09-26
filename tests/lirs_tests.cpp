#include <gtest/gtest.h>

import cache;
import std;

TEST(LIRSCache, EmptyStream)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(LIRSCache, ZeroCapacity)
{
	std::size_t cache_sz = 0;
	EXPECT_THROW({ auto cache = LIRSCache(cache_sz); }, std::invalid_argument);
}

TEST(LIRSCache, AllUniqueLargeCapacity)
{
	std::size_t cache_sz = 10;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 4, 5};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(LIRSCache, AllSameCap1)
{
	std::size_t cache_sz = 1;
	std::vector<cache_key_t> input_arr = {7, 7, 7, 7, 7};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(4, result);
}

TEST(LIRSCache, AllSameCap3)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {7, 7, 7, 7, 7};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(4, result);
}

TEST(LIRSCache, AlternatingCap1)
{
	std::size_t cache_sz = 1;
	std::vector<cache_key_t> input_arr = {1, 2, 1, 2, 1, 2};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(LIRSCache, SimpleRepeatingCap2)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 1, 2, 3};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}
TEST(LIRSCache, NoRepeatsSmallCapacity)
{
	std::size_t cache_sz = 2;
	std::vector<cache_key_t> input_arr = {10, 20, 30, 40, 50};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(0, result);
}

TEST(LIRSCache, SingleItemCap1)
{
	std::size_t cache_sz = 1;
	std::vector<cache_key_t> input_arr = {5, 5, 5};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);
	EXPECT_EQ(2, result);
}

TEST(LIRSCache, ReuseOfNonResidentPromotesHotness)
{
	std::size_t cache_sz = 3;
	std::vector<cache_key_t> input_arr = {1, 2, 3, 4, 2, 2, 5, 6, 2};
	LIRSCache cache(cache_sz);
	auto result = Cache::ComputeHitsForArray(cache, input_arr);

	EXPECT_GE(result, 1);
}
