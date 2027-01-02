#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <cmath>
using namespace std;
typedef long long ll;

int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll W;int M;cin>>N>>W>>M;
 vector<int> L(N),R(N); vector<int> base(N,0);
 for(int i=0;i<N;i++){cin>>L[i]>>R[i];
  base[i]=(L[i]<=R[i])?(R[i]-L[i]+1):(7-L[i]+1+R[i]);}
 ll FW=0; ll Pd[8]={0,0,0,0,0,0,0,0};
 for(int j=0;j<M;j++){ll S,E;cin>>S>>E; ll n=E-S+1; ll full=n/7,rem=n%7;
  FW+=full; int w1=(int)(((S-1)%7)+1);
  for(ll k=0;k<rem;k++){int d=(int)(((w1-1+k)%7)+1); Pd[d]++;} }
 for(int i=0;i<N;i++){
  ll ans=(ll)base[i]*W+(ll)base[i]*FW;
  for(int d=L[i];;d++){int dd=(d-1)%7+1; ans+=Pd[dd]; if(dd==R[i])break;}
  cout<<ans<<"\n";}
 return 0;}
