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
 int N;cin>>N; ll bp=1,bs=1; int best=1;
 for(int i=1;i<=N;i++){ll p,s;cin>>p>>s;
  if(i==1){bp=p;bs=s;best=1;continue;}
  if(s*bp>bs*p){bp=p;bs=s;best=i;} }
 cout<<best<<"\n";return 0;}
