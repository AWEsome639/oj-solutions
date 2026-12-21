#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll M,C;if(scanf("%d %lld %lld",&N,&M,&C)!=3)return 0;vector<ll>a(N);for(int i=0;i<N;i++)scanf("%lld",&a[i]);sort(a.begin(),a.end());
 vector<int> ge(N);for(int i=N-1;i>=0;i--){if(i==N-1||a[i]!=a[i+1])ge[i]=i;else ge[i]=ge[i+1];}
 auto X=[&](ll k)->ll{ if(k>=N)k=0; ll j=(k+C-1)%N; int e=ge[(int)j]; return ((e-k+N)%N)+1; };
 // distinct values & starts
 vector<ll> val;vector<int> st;for(int i=0;i<N;i++)if(i==0||a[i]!=a[i-1]){val.push_back(a[i]);st.push_back(i);}st.push_back(N);
 int d=val.size(); ll ans=0;
 ll w0=val[0]+(M-val.back()); ans+=w0*X(0);
 for(int g=0;g<d-1;g++){ ll w=val[g+1]-val[g]; ll k=st[g+1]; ans+=w*X(k); }
 printf("%lld\n",ans); return 0;}
