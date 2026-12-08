// P1603 斯诺登的密码：数字单词 -> v*v%100 两位，排序拼接去前导 0
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Entry { const char *name; int val; };

int main() {
    static const Entry tab[] = {
        {"zero", 0}, {"one", 1}, {"two", 2}, {"three", 3}, {"four", 4},
        {"five", 5}, {"six", 6}, {"seven", 7}, {"eight", 8}, {"nine", 9},
        {"ten", 10}, {"eleven", 11}, {"twelve", 12}, {"thirteen", 13},
        {"fourteen", 14}, {"fifteen", 15}, {"sixteen", 16}, {"seventeen", 17},
        {"eighteen", 18}, {"nineteen", 19}, {"twenty", 20},
        {"a", 1}, {"both", 2}, {"another", 1}, {"first", 1}, {"second", 2}, {"third", 3}
    };
    const int NT = (int)(sizeof tab / sizeof tab[0]);

    static char raw[8192];
    vector<string> parts;
    int c, n = 0;
    while ((c = getchar()) != EOF) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            if (n < (int)sizeof raw - 1) raw[n++] = (char)((c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c);
        } else {
            if (n > 0) {
                raw[n] = 0;
                for (int k = 0; k < NT; ++k) {
                    if (strcmp(raw, tab[k].name) == 0) {
                        int sq = tab[k].val * tab[k].val % 100;
                        char t[8];
                        snprintf(t, sizeof t, "%02d", sq);
                        parts.push_back(string(t));
                        break;
                    }
                }
                n = 0;
            }
        }
    }
    if (n > 0) {
        raw[n] = 0;
        for (int k = 0; k < NT; ++k) {
            if (strcmp(raw, tab[k].name) == 0) {
                int sq = tab[k].val * tab[k].val % 100;
                char t[8];
                snprintf(t, sizeof t, "%02d", sq);
                parts.push_back(string(t));
                break;
            }
        }
    }

    sort(parts.begin(), parts.end());
    string all;
    for (size_t k = 0; k < parts.size(); ++k) all += parts[k];
    size_t st = 0;
    while (st < all.size() && all[st] == '0') ++st;
    string ans = all.substr(st);
    if (ans.empty()) ans = "0";
    fputs(ans.c_str(), stdout);
    return 0;
}
