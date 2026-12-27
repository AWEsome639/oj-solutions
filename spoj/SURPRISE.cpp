#include <bits/stdc++.h>
// SURPRISE - The Element of Surprise
// Read N, then N lines, reverse each line (including spaces), output

int main() {
    int N;
    std::cin >> N;
    std::cin.ignore(); // consume the newline after N

    for (int i = 0; i < N; ++i) {
        std::string line;
        std::getline(std::cin, line);

        // Remove trailing '\r' if present (for Windows line endings)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::reverse(line.begin(), line.end());
        std::cout << line << '\n';
    }
    return 0;
}
