#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<int> A(N);
    int mx=0;
    for(int i=0;i<N;i++){ scanf("%d",&A[i]); mx=max(mx,A[i]); }
    vector<int> last(mx+1, -1);
    int best=0, l=0;
    for(int r=0;r<N;r++){
        if(last[A[r]]>=l) l=last[A[r]]+1;
        last[A[r]]=r;
        best=max(best, r-l+1);
    }
    printf("%d\n",best);
    return 0;
}
