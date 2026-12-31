#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N,M;
int main(){
    scanf("%d %d",&N,&M);
    vector<int> S(N), L(N), d(N), P(N);
    for(int i=0;i<N;i++){ scanf("%d %d",&S[i],&L[i]); S[i]--; d[i]=M-L[i]; P[i]=(S[i]+L[i])%M; }
    // data: gaps, 2 copies ; query: A_i = [S_i, S_i+L_i-1], all starts <= 2M
    int K=2*N;
    vector<int> ds(K), de(K);
    for(int i=0;i<N;i++){ ds[i]=P[i]; de[i]=P[i]+d[i]-1; ds[i+N]=P[i]+M; de[i+N]=P[i]+M+d[i]-1; }
    vector<int> alls(ds); sort(alls.begin(),alls.end()); alls.erase(unique(alls.begin(),alls.end()),alls.end());
    int U=alls.size();
    vector<int> bit(U+2,0);
    vector<int> ord(K); for(int i=0;i<K;i++) ord[i]=i;
    sort(ord.begin(),ord.end(),[&](int a,int b){ return de[a]<de[b]; });
    vector<int> qo(N); for(int i=0;i<N;i++) qo[i]=i;
    sort(qo.begin(),qo.end(),[&](int a,int b){ return S[a]+L[a] < S[b]+L[b]; });
    ll cnt=0; int p=0;
    for(int qi=0; qi<N; qi++){
        int i=qo[qi]; int lim=S[i]+L[i]-1;
        while(p<K && de[ord[p]]<=lim){
            int x=ord[p]; p++;
            int pos=(int)(lower_bound(alls.begin(),alls.end(),ds[x])-alls.begin())+1;
            for(int q=pos;q<=U;q+=q&-q) bit[q]++;
        }
        int base=(int)(lower_bound(alls.begin(),alls.end(),S[i])-alls.begin()); // count starts >= S[i]
        // total inserted - count starts < S[i]
        ll tot=0; for(int q=U;q>0;q-=q&-q) tot+=bit[q];
        ll less=0; for(int q=base;q>0;q-=q&-q) less+=bit[q];
        cnt += tot-less;
    }
    printf("%lld\n",cnt/2);
    return 0;
}
