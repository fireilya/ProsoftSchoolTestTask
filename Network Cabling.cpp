#include <iostream>
#include <algorithm>
#include <numeric>
#include <list>

struct Point { int x; int y; };

int main()
{
	int houseCount, houseX, houseY, maxX = INT32_MIN, minX = INT32_MAX;
	std::list<Point> houses;
	std::cin >> houseCount;
	for (size_t i = 0; i < houseCount; ++i)
	{
		std::cin >> houseX >> houseY;
		houses.push_back({ houseX, houseY });
		maxX = std::max(maxX, houseX);
		minX = std::min(minX, houseX);
	}
	int64_t optimalCablePosition = std::accumulate(
		houses.cbegin(), 
		houses.cend(), 
		0ll, 
		[](const int64_t a, const Point b) { return a + b.y; }) / houseCount;

	while (true)
	{
		uint32_t houseUpCount = 0, houseDownCount = 0, houseOnLineCount = 0;
		uint32_t minUpDistance = UINT32_MAX, minDownDistance = UINT32_MAX;
		for (const auto& house : houses)
		{
			if (house.y > optimalCablePosition) 
			{ 
				++houseUpCount; 
				minUpDistance = std::min(static_cast<uint32_t>(house.y - optimalCablePosition), minUpDistance); 
			}
			else if (house.y < optimalCablePosition) 
			{
				++houseDownCount; 
				minDownDistance = std::min(static_cast<uint32_t>(optimalCablePosition - house.y), minDownDistance);
			}
			else ++houseOnLineCount;
		}
		if (houseUpCount > houseDownCount + houseOnLineCount) optimalCablePosition += minUpDistance;
		else if (houseDownCount > houseUpCount + houseOnLineCount) optimalCablePosition -= minDownDistance;
		else break;
	}

	size_t totalLength = 0;
	for (const auto& house : houses) totalLength += std::llabs(optimalCablePosition - house.y);
	std::cout << totalLength + (maxX - minX) << std::endl;
}