export module cache:lirs;

import :types;
import :base;
import std;

export class LIRSCache final : public Cache
{
      public:
	explicit LIRSCache(const std::size_t capacity);

	void Put(cache_key_t key) override final;

      private:
	static const std::uint64_t HIR_CAPACITY_RATIO = 4;

	struct Entry
	{
		cache_key_t key{};
		bool is_resident{false};
		bool is_LIR{false};
		bool in_recency_stack{false};
		bool in_hir_recency_stack{false};
		std::list<cache_key_t>::iterator s_it{};
		std::list<cache_key_t>::iterator q_it{};
	};

	inline void move_to_s_top(Entry &e);
	inline void ensure_room_for_new_resident();
	inline void promote_to_LIR(Entry &e);
	inline void demote_bottom_LIR_to_HIR();
	inline void evict_hir_tail();
	inline void prune_stack_bottom();
	inline bool access(cache_key_t key);
	inline void move_new_HIR_resident(Entry &e_new);

	std::list<cache_key_t> recency_stack_;
	std::list<cache_key_t> hir_recency_stack_;
	std::unordered_map<cache_key_t, Entry> entries_;
	std::size_t hir_capacity_{1};
	std::size_t resident_size_{0};
};
