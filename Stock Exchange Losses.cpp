#include <iostream>

int main()
{
	int stocksCount, buf;
	int max = 0, min = 0, maxDifferent = 0;
	std::cin >> stocksCount;
	for (size_t i = 0; i < stocksCount; ++i)
	{
		std::cin >> buf;
		max = std::max(max, buf);
		min = (buf < max) ? std::min(min, buf) : max;
		maxDifferent = std::max(maxDifferent, max - min);
	}
	std::cout << -maxDifferent << std::endl;
}