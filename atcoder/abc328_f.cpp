#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N, Q;
vector<int> par;
vector<ll> pv;

int find(int x){
    if(par[x] == x) return x;
    int r = find(par[x]);
    pv[x] += pv[par[x]];
    return par[x] = r;
}

int main(){
    if(scanf("%d %d", &N, &Q) != 2) return 0;
    par.resize(N + 1);
    pv.assign(N + 1, 0);
    for(int i = 1; i <= N; ++i) par[i] = i;
    vector<int> res;
    for(int i = 1; i <= Q; ++i){
        int a, b; ll d;
        scanf("%d %d %lld", &a, &b, &d);
        int ra = find(a), rb = find(b);
        if(ra == rb){
            if(pv[a] - pv[b] == d) res.push_back(i);
        } else {
            par[ra] = rb;
            pv[ra] = pv[b] + d - pv[a];
            res.push_back(i);
        }
    }
    for(size_t i = 0; i < res.size(); ++i){
        if(i) printf(" ");
        printf("%d", res[i]);
    }
    printf("\n");
    return 0;
}
