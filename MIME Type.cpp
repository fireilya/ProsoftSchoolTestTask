#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>

int main()
{
    int mimeCount, filesCount;
    std::cin >> mimeCount >> filesCount;
    std::unordered_map<std::string, std::string> mimeTable;
    mimeTable.reserve(mimeCount);
    for (int i = 0; i < mimeCount; i++) {
        std::string fileExtension; 
        std::string mimeType;
        std::cin >> fileExtension >> mimeType;
        std::for_each(fileExtension.begin(), fileExtension.end(), [](char& c) { c = std::tolower(c); });
        mimeTable[fileExtension] = mimeType;
    }
    for (int i = 0; i < filesCount; i++) {
        std::string fileName;
        std::cin >> fileName;
        size_t lastPointIndex = fileName.rfind('.');
        if (lastPointIndex == std::string::npos || lastPointIndex == fileName.size() - 1)
        {
            std::cout << "UNKNOWN" << std::endl;
            continue;
        }
        std::string extension(fileName.substr(lastPointIndex + 1));
        std::for_each(extension.begin(), extension.end(), [](char& c) { c = std::tolower(c); });
        const auto mimeIterator = mimeTable.find(extension);
        if (mimeIterator == mimeTable.cend()) printf("UNKNOWN\n");
        else std::cout << mimeIterator->second << std::endl;
    }
}