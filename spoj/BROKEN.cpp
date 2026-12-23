#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        int m = atoi(line.c_str());
        if (m == 0) {
            break;
        }

        string text;
        if (!getline(cin, text)) {
            break;
        }
        if (!text.empty() && text.back() == '\r') {
            text.pop_back();
        }

        int cnt[256] = {0};
        int distinct = 0;
        int left = 0;
        int best = 0;

        for (int right = 0; right < static_cast<int>(text.size()); ++right) {
            unsigned char c = static_cast<unsigned char>(text[right]);
            if (cnt[c]++ == 0) {
                ++distinct;
            }

            while (distinct > m) {
                unsigned char d = static_cast<unsigned char>(text[left++]);
                if (--cnt[d] == 0) {
                    --distinct;
                }
            }

            best = max(best, right - left + 1);
        }

        cout << best << '\n';
    }

    return 0;
}
