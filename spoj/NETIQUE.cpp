#include <bits/stdc++.h>
using namespace std;

static inline bool isletter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static inline bool isdigitc(char c) { return c >= '0' && c <= '9'; }
static inline bool isupper_(char c) { return c >= 'A' && c <= 'Z'; }
static inline bool ispunctc(char c) { return c != ' ' && !isletter(c) && !isdigitc(c); }

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "#") break;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        int n = (int)line.size();
        bool sus = false;
        for (int i = 0; i + 1 < n; ++i) {
            char a = line[i], b = line[i+1];
            if (isupper_(a) && isupper_(b)) sus = true;
            if ((isdigitc(a) && isletter(b)) || (isletter(a) && isdigitc(b))) sus = true;
            if (ispunctc(a) && ispunctc(b) && a != '"' && b != '"') sus = true;
        }
        for (int i = 0; i < n && !sus; ++i) {
            if (line[i] == ' ') continue;
            bool leftSpace = (i == 0) || line[i-1] == ' ';
            bool rightSpace = (i == n-1) || line[i+1] == ' ';
            if (leftSpace && rightSpace) {
                char c = line[i];
                if (c != 'a' && c != 'A' && c != 'I') sus = true;
            }
        }
        printf("%s\n", sus ? "suspicious" : "OK");
    }
    return 0;
}
