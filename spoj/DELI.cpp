#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int L, N;
    cin >> L >> N;

    unordered_map<string, string> irregular;
    for (int i = 0; i < L; ++i) {
        string s, p;
        cin >> s >> p;
        irregular[s] = p;
    }

    auto is_vowel = [](char c) {
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
    };

    for (int i = 0; i < N; ++i) {
        string w;
        cin >> w;

        if (irregular.count(w)) {
            cout << irregular[w] << '\n';
            continue;
        }

        int len = (int)w.size();
        if (len >= 2 && w.back() == 'y' && !is_vowel(w[len - 2])) {
            w.pop_back();
            w += "ies";
        } else if (w.back() == 'o' || w.back() == 's' || w.back() == 'x' ||
                   (len >= 2 && w.substr(len - 2) == "ch") ||
                   (len >= 2 && w.substr(len - 2) == "sh")) {
            w += "es";
        } else {
            w += "s";
        }

        cout << w << '\n';
    }

    return 0;
}
