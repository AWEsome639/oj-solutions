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
 int N,M;cin>>N>>M; int r1=N+1,r2=0,c1=M+1,c2=0;
 for(int i=0;i<N;i++){string s;cin>>s;
  for(int j=0;j<M;j++) if(s[j]=='#'){
   if(i+1<r1)r1=i+1; if(i+1>r2)r2=i+1;
   if(j+1<c1)c1=j+1; if(j+1>c2)c2=j+1; } }
 cout<<(ll)(r2-r1+1)*(c2-c1+1)<<"\n";return 0;}
