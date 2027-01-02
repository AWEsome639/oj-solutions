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
 int N;ll P;cin>>N>>P; ll cnt=0;
 for(int i=0;i<N;i++){ll h;cin>>h; if(P>=h){P-=h;cnt++;} else P+=h;}
 cout<<cnt<<"\n";return 0;}
