#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<long long> A(N),B(N),C(M),D(M);
    for(int i=0;i<N;i++) scanf("%lld",&A[i]);
    for(int i=0;i<N;i++) scanf("%lld",&B[i]);
    for(int i=0;i<M;i++) scanf("%lld",&C[i]);
    for(int i=0;i<M;i++) scanf("%lld",&D[i]);
    vector<pair<long long,long long>> ch(N), bx(M);
    for(int i=0;i<N;i++) ch[i]={A[i],B[i]};
    for(int i=0;i<M;i++) bx[i]={C[i],D[i]};
    sort(ch.begin(),ch.end(),[](const pair<long long,long long>&p,const pair<long long,long long>&q){return p.first>q.first;});
    sort(bx.begin(),bx.end(),[](const pair<long long,long long>&p,const pair<long long,long long>&q){return p.first>q.first;});
    multiset<long long> st;
    int j=0; bool ok=true;
    for(int i=0;i<N;i++){
        while(j<M && bx[j].first>=ch[i].first){ st.insert(bx[j].second); j++; }
        multiset<long long>::iterator it=st.lower_bound(ch[i].second);
        if(it==st.end()){ ok=false; break; }
        st.erase(it);
    }
    puts(ok?"Yes":"No");
    return 0;
}
