#include <iostream>
#include <algorithm>
#include <vector>



int main()
{
	int initNumber, lineNumber;
	std::cin >> initNumber >> lineNumber;
	std::vector<int> currentLine, newLine;
	currentLine.emplace_back(initNumber);
	for (size_t i = 1; i < lineNumber; ++i)
	{
		int previousDigit = -1, repeatedCount = 1;
		for (const int digit : currentLine)
		{
			if (previousDigit == -1) { previousDigit = digit; continue; }
			if (previousDigit == digit) ++repeatedCount;
			else
			{
				newLine.emplace_back(repeatedCount);
				newLine.emplace_back(previousDigit);
				previousDigit = digit;
				repeatedCount = 1;
			}
		}
		newLine.emplace_back(repeatedCount);
		newLine.emplace_back(currentLine.back());
		currentLine = newLine;
		newLine.clear();
	}

	for (size_t i = 0; i < currentLine.size(); ++i) 
		std::cout << currentLine[i] << (i == currentLine.size() - 1 ? "" : " ");
	std::cout << std::endl;
}
