// Luogu P1601 High precision addition template
// Add two non-negative integers up to 10^500.
// Digits are stored in reverse order in a vector, carry from low to high.
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
vector<int> parse(const string &s) {
    vector<int> v;
    for (int i = (int)s.size() - 1; i >= 0; i--) v.push_back(s[i] - '0');
    return v;
}
int main() {
    char buf[2005];
    string sa, sb;
    if (scanf("%2000s", buf) != 1) return 0;
    sa = buf;
    if (scanf("%2000s", buf) != 1) return 0;
    sb = buf;
    vector<int> a = parse(sa), b = parse(sb);
    vector<int> c(max(a.size(), b.size()) + 1, 0);
    for (size_t i = 0; i < a.size(); i++) c[i] += a[i];
    for (size_t i = 0; i < b.size(); i++) c[i] += b[i];
    for (size_t i = 0; i + 1 < c.size(); i++) {
        if (c[i] >= 10) {
            c[i + 1] += c[i] / 10;
            c[i] %= 10;
        }
    }
    int top = (int)c.size() - 1;
    while (top > 0 && c[top] == 0) top--;
    for (int i = top; i >= 0; i--) putchar('0' + c[i]);
    putchar('\n');
    return 0;
}
