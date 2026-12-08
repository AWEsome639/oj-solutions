// P1320 Compression technique (continued): encode a dot matrix by run lengths
// The input arrives as several lines forming one N by N picture. First join all
// of them into one linear string, then greedily emit run lengths alternating
// between zeros and ones, beginning with a run of zeros. Print N first, then
// every run length separated by a single space.
// Pure ASCII source. C++14. N is between 3 and 200.
#include <cstdio>
#include <cstring>

char grid[40005];
char line[405];

int main() {
    int n = 0;
    int len = 0;
    while (scanf("%200s", line) == 1) {
        int k = (int)strlen(line);
        if (n == 0) n = k;
        for (int i = 0; i < k; ++i) grid[len++] = line[i];
    }
    if (n == 0) return 0;
    printf("%d", n);
    int i = 0;
    int cur = 0;
    int total = n * n;
    if (len < total) total = len;
    while (i < total) {
        int j = i;
        while (j < total && (grid[j] - '0') == cur) ++j;
        printf(" %d", j - i);
        i = j;
        cur ^= 1;
    }
    printf("\n");
    return 0;
}
