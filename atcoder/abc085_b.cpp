#include <bits/stdc++.h>
// Kagami mochi problem solution
// Author: OpenAI

int main() {
    int N;
    std::cin >> N;
    std::set<int> diameters;
    for (int i = 0; i < N; ++i) {
        int d;
        std::cin >> d;
        diameters.insert(d);
    }
    // The maximum number of layers is the number of unique diameters
    std::cout << diameters.size() << std::endl;
    return 0;
}
