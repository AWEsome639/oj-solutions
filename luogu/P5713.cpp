// P5713 Luogu team system: making n problems locally costs 5 minutes each,
// while the Luogu team costs 11 minutes once plus 3 minutes per problem.
// Print Local when the local total is smaller, otherwise print Luogu.
#include <cstdio>
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int local = 5 * n;
    int team = 11 + 3 * n;
    printf("%s\n", local < team ? "Local" : "Luogu");
    return 0;
}
