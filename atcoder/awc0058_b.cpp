#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N,M;long long K;cin>>N>>M>>K;vector<long long>H(N);for(auto&x:H)cin>>x;
vector<long long>e(N,0);for(int i=0;i<N;i++)if(H[i]>=K)e[i]=H[i];
long long best=0,s=0;int l=0;
for(int r=0;r<N;r++){s+=e[r];while(r-l+1>M){s-=e[l];l++;}best=max(best,s);}
cout<<best<<"\n";return 0;}
