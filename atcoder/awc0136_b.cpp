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
 int N,M;cin>>N>>M; vector<ll> A(N),B(M);
 for(int i=0;i<N;i++)cin>>A[i];
 ll cur=1LL<<62;
 for(int j=0;j<M;j++){cin>>B[j]; if(B[j]<cur)cur=B[j];}
 ll cnt=0;
 for(int i=0;i<N;i++){ if(A[i]<=cur){cnt++;cur-=A[i];} }
 cout<<cnt<<"\n";return 0;}
