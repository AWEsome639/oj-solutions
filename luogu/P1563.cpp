// Luogu P1563 Toy puzzle (NOIP 2016 senior group day1 T1)
// n figures in a circle, given facing direction (0 inside, 1 outside)
// and profession; follow m instructions of counting left/right.
// Same direction as the instruction side means index decreases.
#include <cstdio>
using namespace std;
char name[100005][12];
int face[100005];
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++) {
        scanf("%d %s", &face[i], name[i]);
    }
    int pos = 0;
    for (int i = 0; i < m; i++) {
        int a, s;
        if (scanf("%d %d", &a, &s) != 2) return 0;
        if (a == face[pos]) {
            pos = ((pos - s) % n + n) % n;
        } else {
            pos = (pos + s) % n;
        }
    }
    printf("%s\n", name[pos]);
    return 0;
}
