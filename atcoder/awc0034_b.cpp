#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 vector<int> P(N+1,0); for(int i=1;i<=N-1;i++) cin>>P[i];
 int cur=1, cnt=1;
 while(cur!=N){ cur=P[cur]; cnt++; }
 cout<<cnt<<"\n"; return 0;}
