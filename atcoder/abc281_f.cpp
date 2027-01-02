#include <bits/stdc++.h>
using namespace std;
int solveRec(vector<int> &v, int bit) {
    if (bit < 0) return 0;
    if (v.size() <= 1) return 0;
    vector<int> z, o;
    for (int x : v) { if ((x >> bit) & 1) o.push_back(x); else z.push_back(x); }
    if (z.empty()) return solveRec(o, bit - 1);
    if (o.empty()) return solveRec(z, bit - 1);
    int a = solveRec(z, bit - 1), b = solveRec(o, bit - 1);
    return (1 << bit) + min(a, b);
}
int main(){
    int N;
    scanf("%d", &N);
    vector<int> a(N);
    for (int i = 0; i < N; i++) scanf("%d", &a[i]);
    printf("%d\n", solveRec(a, 29));
    return 0;
}
