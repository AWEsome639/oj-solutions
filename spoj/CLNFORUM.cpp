#include <bits/stdc++.h>
// CLNFORUM - sms language correction
// Replace whole words according to mapping, preserve spaces

int main() {
    std::unordered_map<std::string, std::string> mp = {
        {"8", "ate"},
        {"w8", "wait"},
        {"gr8", "great"},
        {"4", "for"},
        {"b4", "before"}
    };
    int T;
    std::cin >> T;
    std::cin.ignore(); // consume newline after T
    while (T--) {
        std::string line;
        std::getline(std::cin, line);
        std::string res;
        size_t i = 0, n = line.size();
        while (i < n) {
            if (line[i] == ' ') {
                // preserve all consecutive spaces
                res += line[i];
                ++i;
            } else {
                // extract word
                size_t j = i;
                while (j < n && line[j] != ' ') ++j;
                std::string word = line.substr(i, j - i);
                auto it = mp.find(word);
                if (it != mp.end())
                    res += it->second;
                else
                    res += word;
                i = j;
            }
        }
        std::cout << res << '\n';
    }
    return 0;
}
