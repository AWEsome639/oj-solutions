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
 int N;cin>>N; vector<ll> H(N);
 for(int i=0;i<N;i++)cin>>H[i];
 ll cnt=0,cur=-1;
 for(int i=N-1;i>=0;i--){ if(H[i]>=cur){cnt++;cur=H[i];} }
 cout<<cnt<<"\n";return 0;}
