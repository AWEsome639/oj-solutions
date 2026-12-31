#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N;
int lo[200005], hi[200005];
int main(){
    scanf("%d",&N);
    for(int i=0;i<=N;i++){ lo[i]=INT_MAX; hi[i]=INT_MIN; }
    for(int i=0;i<N;i++){ int x,c; scanf("%d %d",&x,&c); lo[c]=min(lo[c],x); hi[c]=max(hi[c],x); }
    vector<int> cs;
    for(int c=0;c<=N;c++) if(lo[c]!=INT_MAX) cs.push_back(c);
    sort(cs.begin(), cs.end());
    ll dL=0, dR=0; int pL=0, pR=0;
    for(size_t k=0;k<cs.size();k++){
        int c=cs[k]; ll L=lo[c], R=hi[c], span=R-L;
        ll nL = min(dL + llabs(pL - R), dR + llabs(pR - R)) + span;
        ll nR = min(dL + llabs(pL - L), dR + llabs(pR - L)) + span;
        dL=nL; dR=nR; pL=L; pR=R;
    }
    printf("%lld\n", min(dL + llabs(pL), dR + llabs(pR)));
    return 0;
}
