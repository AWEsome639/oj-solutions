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
 int N;ll K;cin>>N>>K; vector<ll> A(N);
 for(int i=0;i<N;i++)cin>>A[i];
 const ll NEG=-(1LL<<60);
 ll no=0, yes=A[0];
 for(int i=1;i<N;i++){
  ll nyes=A[i]+max(no, yes-K);
  ll nno=max(no,yes);
  yes=nyes; no=nno;
 }
 cout<<max(no,yes)<<"\n";return 0;}
