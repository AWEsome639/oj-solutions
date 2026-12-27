#include <bits/stdc++.h>
using namespace std;

// List of first several primes, enough for n <= 2e9
const int primes[] = {2,3,5,7,11,13,17,19,23,29,31};

// Variables to record the answer
int best_num = 1;
int best_divs = 1;
int n;

// Recursive DFS to generate anti-primes
void dfs(int idx, int last_exp, int curr_num, int curr_divs) {
    // If current number is better, update answer
    if (curr_divs > best_divs || (curr_divs == best_divs && curr_num < best_num)) {
        best_divs = curr_divs;
        best_num = curr_num;
    }
    // Try to add next prime with exponent from 1 to last_exp
    if (idx >= (int)(sizeof(primes)/sizeof(primes[0]))) return;
    int p = primes[idx];
    long long num = curr_num;
    for (int exp = 1; exp <= last_exp; ++exp) {
        num *= p;
        if (num > n) break;
        dfs(idx+1, exp, (int)num, curr_divs*(exp+1));
    }
}

int main() {
    // Read input
    scanf("%d", &n);
    dfs(0, 30, 1, 1);
    printf("%d\n", best_num);
    return 0;
}
