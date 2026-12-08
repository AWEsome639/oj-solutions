// Luogu P1303 A*B Problem, high precision multiplication
// Multiply two non-negative integers of at most 10^2000.
// Grade school multiplication on reversed digit arrays,
// then strip leading zeros and print the result.
#include <cstdio>
#include <vector>
#include <string>
using namespace std;
vector<int> parse(const string &s) {
    vector<int> v;
    for (int i = (int)s.size() - 1; i >= 0; i--) v.push_back(s[i] - '0');
    return v;
}
int main() {
    char buf[5005];
    string sa, sb;
    if (scanf("%5000s", buf) != 1) return 0;
    sa = buf;
    if (scanf("%5000s", buf) != 1) return 0;
    sb = buf;
    vector<int> a = parse(sa), b = parse(sb);
    vector<int> c(a.size() + b.size() + 1, 0);
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] == 0) continue;
        int carry = 0;
        for (size_t j = 0; j < b.size(); j++) {
            int cur = c[i + j] + a[i] * b[j] + carry;
            c[i + j] = cur % 10;
            carry = cur / 10;
        }
        size_t k = i + b.size();
        while (carry > 0) {
            int cur = c[k] + carry;
            c[k] = cur % 10;
            carry = cur / 10;
            k++;
        }
    }
    int top = (int)c.size() - 1;
    while (top > 0 && c[top] == 0) top--;
    for (int i = top; i >= 0; i--) putchar('0' + c[i]);
    putchar('\n');
    return 0;
}
