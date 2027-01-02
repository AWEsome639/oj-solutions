/* MGSINFOB - Russian Year 5 Problem
 * Find the two indices (1-based) whose values sum to 100, one per line.
 */
#include <cstdio>
#include <map>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    map<int, int> pos;
    for (int i = 1; i <= N; i++) {
        int t;
        scanf("%d", &t);
        int need = 100 - t;
        if (pos.count(need)) {
            printf("%d\n%d\n", pos[need], i);
            return 0;
        }
        pos[t] = i;
    }
    return 0;
}
