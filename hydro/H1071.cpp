#include <bits/stdc++.h>
using namespace std;
static const int M = 1 << 20;
static int hcnt[M];
static inline unsigned long long splitmix64(unsigned long long x){
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;
static inline int gc(){
    if(ipos >= ilen){ ilen = fread(ibuf, 1, 1 << 20, stdin); ipos = 0; if(ilen == 0) return -1; }
    return ibuf[ipos++];
}
static int nextInt(){
    int c = gc();
    while(c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while(c >= '0' && c <= '9'){ x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
int main(){
    int n = nextInt(), k = nextInt();
    if(k == 1){ puts("Yes"); return 0; }
    for(int i = 0; i < n; ++i){
        unsigned int x = (unsigned int)nextInt();
        unsigned long long h = splitmix64((unsigned long long)x);
        hcnt[h & (M - 1)]++;
    }
    for(int i = 0; i < M; ++i){
        if(hcnt[i] % k != 0){ puts("No"); return 0; }
    }
    puts("Yes");
    return 0;
}
