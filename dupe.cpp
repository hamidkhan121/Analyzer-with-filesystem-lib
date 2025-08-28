#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>
using namespace std;
namespace fs = filesystem;

int main()
{
    string folderPath;
    std::cout << "Enter the folder Path: ";
    std::cin >> folderPath;

    vector<pair<string, uintmax_t>> file; //filename, size

    //Loop through directory
    for (const auto& entry : fs::directory_iterator(folderPath))
    {
        if (entry.is_regular_file())
        {
            uintmax_t size = fs::file_size(entry.path());
            file.push_back({entry.path().filename().string(), size});
        }
    }

    if (file.empty()) {
        cout << "No file found in the folder." << endl;
        return 0;
    }

    //find smallest file
    auto smallest = min_element(file.begin(), file.end(),
        [](const auto& a, const auto& b) { return a.second < b.second;});

    //largest file
    auto largest = max_element(file.begin(), file.end(),
        [](const auto& a, const auto& b) { return a.second < b.second;});


    cout << "Smallest file: " << smallest->first << " ( " << smallest->second << "byte" << endl;
    cout << "Largest file: " << largest->first << " ( " << largest->second << "byte" << endl;

    return 0;
}
