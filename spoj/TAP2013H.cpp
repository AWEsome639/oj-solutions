#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static const int LIM = 1000000;
static int spf[LIM + 1];
static int sopfr[LIM + 1];
static int ord[LIM + 1];
int main(){
    for (int i = 2; i <= LIM; i++){
        if (!spf[i]){
            for (int j = i; j <= LIM; j += i) if (!spf[j]) spf[j] = i;
        }
    }
    sopfr[1] = 0;
    for (int i = 2; i <= LIM; i++){
        int p = spf[i], v = i;
        while (v % p == 0) v /= p;
        sopfr[i] = sopfr[v] + p;
    }
    vector<vector<int> > pos;   // pos[k] = sorted list of n with order k
    pos.resize(30);
    for (int i = 2; i <= LIM; i++){
        int o;
        if (spf[i] == i) o = 1;                 // prime
        else o = 1 + ord[sopfr[i]];             // sopfr[i] < i for composite i
        ord[i] = o;
        if (o < 30) pos[o].push_back(i);
    }
    int P;
    if (scanf("%d", &P) != 1) return 0;
    while (P--){
        int A, B, K; scanf("%d %d %d", &A, &B, &K);
        if (K >= 30){ printf("0\n"); continue; }
        vector<int> &v = pos[K];
        int lo = (int)(lower_bound(v.begin(), v.end(), A) - v.begin());
        int hi = (int)(upper_bound(v.begin(), v.end(), B) - v.begin());
        printf("%d\n", hi - lo);
    }
    return 0;
}
