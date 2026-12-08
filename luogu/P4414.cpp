// P4414 ABC (COCI 2006/2007 #2): three integers are given out of order and the
// second line tells the order they must be printed in. Sort the numbers, then
// map A, B and C to the smallest, the middle and the largest value.
#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;
int main() {
    int v[3];
    if (scanf("%d %d %d", &v[0], &v[1], &v[2]) != 3) return 0;
    char s[8] = {0};
    if (scanf("%7s", s) != 1) return 0;
    sort(v, v + 3);
    for (int i = 0; i < 3 && s[i]; i++) {
        printf("%d%c", v[s[i] - 'A'], i == 2 ? '\n' : ' ');
    }
    return 0;
}
