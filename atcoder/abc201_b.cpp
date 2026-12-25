#include <bits/stdc++.h>
// Read N mountains with name and height, output the name of the second highest

int main() {
    int N;
    std::cin >> N;
    std::vector<std::pair<int, std::string>> mountains;
    for (int i = 0; i < N; ++i) {
        std::string name;
        int height;
        std::cin >> name >> height;
        mountains.emplace_back(height, name);
    }
    // Sort by height descending
    std::sort(mountains.begin(), mountains.end(), std::greater<std::pair<int, std::string>>());
    // Output the name of the second highest
    std::cout << mountains[1].second << std::endl;
    return 0;
}
