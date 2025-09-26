module cache;
import :lirs;

import std;

LIRSCache::LIRSCache(const std::size_t capacity)
    : Cache(capacity), hir_capacity_(capacity < HIR_CAPACITY_RATIO ? 1 : (capacity / HIR_CAPACITY_RATIO))
{
	if (hir_capacity_ > capacity_)
		hir_capacity_ = capacity_;
}

void LIRSCache::Put(cache_key_t key)
{
	access(key);
}

inline void LIRSCache::move_to_s_top(Entry &e)
{
	if (e.in_recency_stack)
		recency_stack_.erase(e.s_it);
	else
		e.in_recency_stack = true;

	recency_stack_.push_front(e.key);
	e.s_it = recency_stack_.begin();
}

inline void LIRSCache::ensure_room_for_new_resident()
{
	if (resident_size_ < capacity_)
		return;

	if (!hir_recency_stack_.empty())
	{
		evict_hir_tail();
		return;
	}
	demote_bottom_LIR_to_HIR();
	if (!hir_recency_stack_.empty())
		evict_hir_tail();
}

inline void LIRSCache::promote_to_LIR(Entry &e)
{
	e.is_LIR = true;
	if (e.in_hir_recency_stack)
	{
		hir_recency_stack_.erase(e.q_it);
		e.in_hir_recency_stack = false;
	}
}

inline void LIRSCache::demote_bottom_LIR_to_HIR()
{
	for (auto it = recency_stack_.rbegin(); it != recency_stack_.rend(); ++it)
	{
		auto mit = entries_.find(*it);
		if (mit == entries_.end())
			continue;

		Entry &d = mit->second;

		if (!d.is_LIR)
			continue;

		d.is_LIR = false;
		if (!d.is_resident)
		{
			d.is_resident = true;
			++resident_size_;
		}
		hir_recency_stack_.push_front(d.key);
		d.in_hir_recency_stack = true;
		d.q_it = hir_recency_stack_.begin();

		while (hir_recency_stack_.size() > hir_capacity_)
			evict_hir_tail();
		return;
	}
}

inline void LIRSCache::evict_hir_tail()
{
	if (hir_recency_stack_.empty())
		return;

	cache_key_t k = hir_recency_stack_.back();
	hir_recency_stack_.pop_back();

	auto mit = entries_.find(k);

	if (mit == entries_.end())
		return;

	Entry &e = mit->second;
	e.in_hir_recency_stack = false;

	if (e.is_resident)
	{
		e.is_resident = false;
		if (resident_size_ > 0)
			--resident_size_;
	}
}


inline bool LIRSCache::access(cache_key_t key)
{
	auto it = entries_.find(key);

	if (it == entries_.end())
	{
		Entry e = {.key = key};
		move_new_HIR_resident(e);
		return false;
	}

	Entry &entry = it->second;

	move_to_s_top(entry);

	if (entry.is_resident)
	{
		++hit_count_;

		if (entry.is_LIR)
		{
			prune_stack_bottom();
			return true;
		}

		promote_to_LIR(entry);
		demote_bottom_LIR_to_HIR();
		prune_stack_bottom();
		return true;
	}

	ensure_room_for_new_resident();
	entry.is_resident = true;
	++resident_size_;

	promote_to_LIR(entry);
	demote_bottom_LIR_to_HIR();
	prune_stack_bottom();
	return false;
}

inline void LIRSCache::prune_stack_bottom()
{
	while (!recency_stack_.empty())
	{
		cache_key_t k = recency_stack_.back();
		auto mit = entries_.find(k);

		if (mit == entries_.end())
		{
			recency_stack_.pop_back();
			continue;
		}

		Entry &e = mit->second;

		if (e.is_LIR)
			break;

		e.in_recency_stack = false;
		recency_stack_.pop_back();

		if (!e.is_resident)
			entries_.erase(mit);
	}
}


inline void LIRSCache::move_new_HIR_resident(Entry &e_new)
{
	ensure_room_for_new_resident();

	e_new.is_resident = true;
	e_new.is_LIR = false;
	++resident_size_;

	recency_stack_.push_front(e_new.key);
	e_new.in_recency_stack = true;
	e_new.s_it = recency_stack_.begin();

	hir_recency_stack_.push_front(e_new.key);
	e_new.in_hir_recency_stack = true;
	e_new.q_it = hir_recency_stack_.begin();

	entries_.emplace(e_new.key, e_new);

	while (hir_recency_stack_.size() > hir_capacity_)
		evict_hir_tail();

	prune_stack_bottom();
}
