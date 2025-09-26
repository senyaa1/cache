export module cache:otr;

import :types;
import :base;
import std;

export class OTRCache final : public Cache
{
      public:
	// OTR Cache cannot be implemented as online algorithm, 
	// hence we need to pass input_data in the ctor (duh..)
	explicit OTRCache(const std::vector<cache_key_t> &input_data, const std::size_t capacity);

	void Put(cache_key_t key) override final;

      private:
	inline void evict_one();

	std::size_t put_ptr_;
	std::vector<cache_key_t> input_data_;
	std::unordered_set<cache_key_t> in_cache_;
	std::unordered_map<cache_key_t, std::size_t> next_use_map_;
	std::priority_queue<std::pair<std::size_t, cache_key_t>> heap_;
	std::unordered_map<cache_key_t, std::deque<std::size_t>> future_pos_;
};
