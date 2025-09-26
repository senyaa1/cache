module cache;
import :otr;

import std;

OTRCache::OTRCache(const std::vector<cache_key_t> &input_data, const std::size_t capacity)
    : Cache(capacity), input_data_(input_data), put_ptr_(0)
{
	for (std::size_t i = 0; i < input_data_.size(); ++i)
		future_pos_[input_data_[i]].push_back(i);
}

void OTRCache::Put(cache_key_t key)
{
	if (put_ptr_ == input_data_.size() || input_data_[put_ptr_] != key)
	{
		throw std::logic_error("Input data array does not match current data!");
	}

	auto &dq = future_pos_[key];

	if (!dq.empty() && dq.front() == put_ptr_)
		dq.pop_front();

	std::size_t next_use = dq.empty() ? KEY_INF : dq.front();

	// hit
	if (in_cache_.count(key))
	{
		++hit_count_;
		next_use_map_[key] = next_use;
		heap_.push({next_use, key});
		++put_ptr_;
		return;
	}

	// miss
	if (in_cache_.size() == capacity_)
	{
		evict_one();
	}

	in_cache_.insert(key);
	next_use_map_[key] = next_use;
	heap_.push({next_use, key});
	++put_ptr_;
}

void OTRCache::evict_one()
{
	while (!heap_.empty())
	{
		auto [nu, k] = heap_.top();

		if (!in_cache_.count(k) || next_use_map_[k] != nu)
		{
			heap_.pop();
			continue;
		}

		// evict
		in_cache_.erase(k);
		next_use_map_.erase(k);
		heap_.pop();

		return;
	}
}
