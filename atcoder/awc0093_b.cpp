#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; if(!(cin>>N)) return 0;
 vector<int> P(N+1);
 for(int i=1;i<=N;i++) cin>>P[i];
 vector<char> rec(N+1,0); rec[1]=1; int cur=1, cnt=1;
 while(!rec[P[cur]]){ rec[P[cur]]=1; cur=P[cur]; cnt++; }
 cout<<cnt<<"\n"; return 0;}
