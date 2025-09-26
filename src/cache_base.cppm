export module cache:base;

import :types;

import std;

export class Cache
{
      public:
	Cache() = delete;
	virtual ~Cache() = default;

	virtual void Put(cache_key_t key) = 0;

	const std::size_t Capacity() const noexcept
	{
		return capacity_;
	}

	const std::size_t HitCount() const noexcept
	{
		return hit_count_;
	}

	void ResetHitCount() noexcept
	{
		hit_count_ = 0;
	}

	static std::size_t ComputeHitsForArray(Cache &cache, const std::vector<cache_key_t> &keys)
	{
		for (auto &key : keys)
			cache.Put(key);

		return cache.HitCount();
	}

      protected:
	explicit Cache(std::size_t capacity) : capacity_(capacity), hit_count_(0)
	{
		if (capacity == 0)
			throw std::invalid_argument("Capacity cannot be zero");
	}

	std::size_t capacity_ = 0;
	std::size_t hit_count_ = 0;
};
