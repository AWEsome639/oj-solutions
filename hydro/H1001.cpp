#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

int main() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int n = 0;
    while (c >= '0' && c <= '9') { n = n * 10 + (c - '0'); c = gc(); }

    vector<char> arena;
    arena.reserve((size_t)4000000 + (size_t)n + 16);

    size_t cap = 2;
    while (cap < (size_t)n * 2) cap <<= 1;
    size_t mask = cap - 1;
    vector<int> offs(cap, -1);
    vector<unsigned long long> keys(cap, 0);

    unsigned long long distinct = 0;
    for (int i = 0; i < n; ++i) {
        while (c != -1 && c <= ' ') c = gc();
        if (c == -1) break;
        int off = (int)arena.size();
        unsigned long long h = 1469598103934665603ULL;
        while (c != -1 && c > ' ') {
            unsigned char uc = (unsigned char)c;
            arena.push_back((char)uc);
            h ^= uc;
            h *= 1099511628211ULL;
            c = gc();
        }
        arena.push_back('\0');

        size_t idx = (size_t)h & mask;
        bool dup = false;
        while (offs[idx] != -1) {
            if (keys[idx] == h && strcmp(arena.data() + offs[idx], arena.data() + off) == 0) {
                dup = true;
                break;
            }
            idx = (idx + 1) & mask;
        }
        if (!dup) {
            offs[idx] = off;
            keys[idx] = h;
            ++distinct;
        }
    }
    printf("%llu\n", distinct);
    return 0;
}
