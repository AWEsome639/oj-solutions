#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<pair<ll,int>> v(N);for(int i=0;i<N;i++){ll a;scanf("%lld",&a);v[i]=make_pair(a,i+1);}sort(v.begin(),v.end());
 vector<ll> bestA(6);vector<int> bestI(6);for(int k=0;k<6;k++){bestA[k]=v[k].first;bestI[k]=v[k].second;}
 vector<unsigned char> removed(N+1,0);
 string out;out.reserve((size_t)Q*12);
 while(Q--){int K;scanf("%d",&K);vector<int> b(K);for(int j=0;j<K;j++){scanf("%d",&b[j]);removed[b[j]]=1;}
   for(int k=0;k<6;k++){if(!removed[bestI[k]]){out+=to_string(bestA[k]);out+='\n';break;}}
   for(int j=0;j<K;j++)removed[b[j]]=0;
 }
 fputs(out.c_str(),stdout);return 0;}
