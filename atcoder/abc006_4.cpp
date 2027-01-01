#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> c(N);
    for(int i=0;i<N;i++) scanf("%d",&c[i]);
    vector<int> tails;
    for(int v:c){
        auto it=lower_bound(tails.begin(), tails.end(), v);
        if(it==tails.end()) tails.push_back(v); else *it=v;
    }
    printf("%d\n", N-(int)tails.size());
    return 0;
}
