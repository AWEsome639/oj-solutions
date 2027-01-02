#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static char buf[1<<25];
int main(){
    int N; long long K;
    if(scanf("%d %lld",&N,&K)!=2) return 0;
    vector<int> T(N), U(N);
    for(int i=0;i<N;i++){ scanf("%d",&T[i]); U[i]=T[i]; }
    sort(U.begin(), U.end());
    U.erase(unique(U.begin(), U.end()), U.end());
    int M = (int)U.size();
    vector<int> id(N);
    for(int i=0;i<N;i++) id[i] = (int)(lower_bound(U.begin(), U.end(), T[i]) - U.begin());
    vector<int> cnt(M,0);
    int distinct = 0, best = 0, l = 0;
    for(int r=0;r<N;r++){
        if(cnt[id[r]]++ == 0) distinct++;
        while((long long)(r-l+1) - distinct > K){
            if(--cnt[id[l]] == 0) distinct--;
            l++;
        }
        best = max(best, distinct);
    }
    printf("%d\n", best);
    return 0;
}
