#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; vector<ll> A;
bool check(ll L){
 for(int i=0;i<N;i++) if(A[i]>L) return false;
 map<ll,int> cnt;
 for(int i=0;i<N;i++) if(A[i]<L) cnt[A[i]]++;
 for(map<ll,int>::iterator it=cnt.begin();it!=cnt.end();++it){
  ll x=it->first;int c=it->second;if(c==0)continue;ll y=L-x;
  if(y==x){if(c%2)return false;}
  else{map<ll,int>::iterator jt=cnt.find(y);int cy=(jt==cnt.end()?0:jt->second);if(cy!=c)return false;}
 }
 return true;
}
int main(){if(scanf("%d",&N)!=1)return 0;A.resize(N);for(int i=0;i<N;i++)scanf("%lld",&A[i]);sort(A.begin(),A.end());ll M=A.back();ll S=0;for(int i=0;i<N;i++)S+=A[i];
 vector<ll> cands;cands.push_back(M);
 if(N%2==0&&(2*S)%N==0){ll t=2*S/N;if(t>M)cands.push_back(t);}
 vector<ll> res;for(size_t k=0;k<cands.size();k++)if(check(cands[k]))res.push_back(cands[k]);
 sort(res.begin(),res.end());res.erase(unique(res.begin(),res.end()),res.end());
 for(size_t i=0;i<res.size();i++)printf("%lld%c",res[i],i+1==res.size()?'\n':' ');
 if(res.empty())printf("\n");
 return 0;}
