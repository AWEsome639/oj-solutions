#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<vector<int>> D(N, vector<int>(N));
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) scanf("%d",&D[i][j]);
    vector<vector<long long>> ps(N+1, vector<long long>(N+1,0));
    for(int i=0;i<N;i++) for(int j=0;j<N;j++) ps[i+1][j+1]=D[i][j]+ps[i][j+1]+ps[i+1][j]-ps[i][j];
    int tot=N*N;
    vector<long long> best(tot+1, 0);
    for(int r1=0;r1<N;r1++) for(int r2=r1;r2<N;r2++) for(int c1=0;c1<N;c1++) for(int c2=c1;c2<N;c2++){
        long long s = ps[r2+1][c2+1]-ps[r1][c2+1]-ps[r2+1][c1]+ps[r1][c1];
        int area = (r2-r1+1)*(c2-c1+1);
        if(s>best[area]) best[area]=s;
    }
    vector<long long> pref(tot+1,0);
    for(int a=1;a<=tot;a++) pref[a]=max(pref[a-1], best[a]);
    int Q; scanf("%d",&Q);
    for(int k=0;k<Q;k++){ int P; scanf("%d",&P); if(P>tot) P=tot; printf("%lld\n", pref[P]); }
    return 0;
}
