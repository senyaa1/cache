import std;
import cache;

int main(void)
{
	try
	{
		std::size_t cache_sz = 0, elem_cnt = 0;
		std::cin >> cache_sz >> elem_cnt;

		auto input_arr = std::vector<cache_key_t>(elem_cnt);
		for (auto &elem : input_arr)
			std::cin >> elem;

		// auto cache = OTRCache(input_arr, cache_sz);
		auto cache = LIRSCache(cache_sz);

		auto result = Cache::ComputeHitsForArray(cache, input_arr);
		std::cout << result << std::endl;
		return 0;
	}
	catch (std::exception &e)
	{
		std::cerr << "Exception occured! " << e.what() << std::endl;
		return 1;
	}
}
