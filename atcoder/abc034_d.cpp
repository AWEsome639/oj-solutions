#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ int N,K; if(!(cin>>N)) return 0; cin>>K;
  vector<ll> w(N); vector<ll> p(N);
  for(int i=0;i<N;i++){ ll a,b; cin>>a>>b; w[i]=a; p[i]=b; }
  auto ok=[&](long double m)->bool{
    vector<long double> v(N);
    for(int i=0;i<N;i++) v[i]=(long double)w[i]*((long double)p[i]-m);
    sort(v.begin(), v.end(), greater<long double>());
    long double s=0; for(int i=0;i<K;i++) s+=v[i];
    return s>=0.0L;
  };
  long double lo=0.0L, hi=100.0L;
  for(int it=0;it<300;it++){ long double mid=(lo+hi)/2; if(ok(mid)) lo=mid; else hi=mid; }
  printf("%.10Lf\n", lo);
  return 0; }
