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
 int N;ll D;cin>>N>>D; vector<ll> X(N),P(N);
 ll total=0;
 for(int i=0;i<N;i++){cin>>X[i]>>P[i];total+=P[i];}
 ll best=0,cur=0; int l=0;
 for(int r=0;r<N;r++){ cur+=P[r];
  while(X[r]-X[l]>=D){cur-=P[l];l++;}
  if(cur>best)best=cur; }
 cout<<(total-best)<<"\n";return 0;}
