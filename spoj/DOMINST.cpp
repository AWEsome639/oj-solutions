// DOMINST - Dominant Strings
// j dominates i iff every letter count of j >= count of i and j is a
// proper multiset superset. Output strings not dominated by any other,
// alphabetical order. Multisets encoded as base-11 __int128 codes.
#include <cstdio>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

typedef __int128 lll;

struct LllHash {
    size_t operator()(lll x) const { return (size_t)(x ^ (x >> 64)); }
};

int main() {
    lll pw[26];
    for (int i = 0; i < 26; ++i) pw[i] = (i == 0 ? 1 : pw[i - 1] * 11);

    vector<string> words;
    char buf[64];
    while (scanf("%63s", buf) == 1) words.push_back(string(buf));

    int n = (int)words.size();
    vector<lll> code(n);
    vector<int> clen(n);
    unordered_set<lll, LllHash> seen;
    vector<lll> keys;
    vector<vector<int>> keyArr;

    int minLen = 99, maxLen = 0;
    for (int i = 0; i < n; ++i) {
        int c[26] = {0};
        for (char ch : words[i]) c[ch - 'a']++;
        clen[i] = (int)words[i].size();
        lll x = 0;
        for (int j = 0; j < 26; ++j) x += (lll)c[j] * pw[j];
        code[i] = x;
        minLen = min(minLen, clen[i]);
        maxLen = max(maxLen, clen[i]);
        if (seen.insert(x).second) {
            keys.push_back(x);
            vector<int> arr;
            for (int j = 0; j < 26; ++j)
                for (int t = 0; t < c[j]; ++t) arr.push_back(j);
            keyArr.push_back(arr);
        }
    }

    // Proper superset needs a strictly longer multiset; if all lengths
    // are equal nobody dominates anybody.
    vector<string> out;
    if (minLen == maxLen) {
        out = words;
    } else {
        unordered_set<lll, LllHash> dominated;
        dominated.reserve(keys.size() * 4);
        for (size_t k = 0; k < keys.size(); ++k) {
            int klen = (int)keyArr[k].size();
            if (klen < 2) continue;
            int full = (1 << klen) - 1;
            const vector<int> &arr = keyArr[k];
            for (int m = 1; m < full; ++m) {
                lll sc = 0;
                for (int i = 0; i < klen; ++i)
                    if (m & (1 << i)) sc += pw[arr[i]];
                dominated.insert(sc);
            }
        }
        for (int i = 0; i < n; ++i)
            if (!dominated.count(code[i])) out.push_back(words[i]);
    }

    sort(out.begin(), out.end());
    out.erase(unique(out.begin(), out.end()), out.end());
    for (const string &s : out) printf("%s\n", s.c_str());
    return 0;
}
