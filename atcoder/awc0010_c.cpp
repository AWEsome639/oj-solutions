#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,Q; long long K; if(scanf("%d %lld %d",&N,&K,&Q)!=3) return 0;
    vector<long long> A(N+1);
    vector<int> br(N+1,0);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    for(int i=2;i<=N;i++) br[i]=br[i-1]+(llabs(A[i]-A[i-1])>K?1:0);
    // br[i] = number of breaks among edges 2..i
    while(Q--){
        int l,r; scanf("%d %d",&l,&r);
        if(l>r) swap(l,r);
        int c = (r>=2? br[r]-br[max(l,1)] : 0);
        // edges from l to r-1: breaks counted in br[l+1..r]
        c = 0;
        if(r-1>=l){ c = br[r]-br[l]; }
        printf("%s\n", c==0?"Yes":"No");
    }
    return 0;
}
