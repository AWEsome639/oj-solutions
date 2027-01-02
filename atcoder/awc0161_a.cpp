#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N);
    for(int i=0;i<N;i++) scanf("%d",&A[i]);
    sort(A.begin(), A.end());
    ll best = 0;
    do {
        ll s = 0;
        for(int i=0;i+1<N;i++) s += llabs((ll)A[i]-(ll)A[i+1]);
        best = max(best, s);
    } while(next_permutation(A.begin(), A.end()));
    printf("%lld\n", best);
    return 0;
}
