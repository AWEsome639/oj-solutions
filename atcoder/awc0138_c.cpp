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
 int N;ll K;cin>>N>>K; vector<ll> A(N),B(N);
 for(int i=0;i<N;i++)cin>>A[i]>>B[i];
 ll best=0,sa=0,sb=0; int l=0;
 for(int r=0;r<N;r++){ sa+=A[r];sb+=B[r];
  while(sb>K){sa-=A[l];sb-=B[l];l++;}
  if(sa>best)best=sa; }
 cout<<best<<"\n";return 0;}
