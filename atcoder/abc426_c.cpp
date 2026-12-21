#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N,Q;scanf("%d %d",&N,&Q);map<int,ll> mp;for(int i=1;i<=N;i++)mp[i]=1;string out;out.reserve(Q*3);
 while(Q--){int X,Y;scanf("%d %d",&X,&Y);ll c=0;auto it=mp.begin();while(it!=mp.end()&&it->first<=X){c+=it->second;it=mp.erase(it);}if(c>0)mp[Y]+=c;out+=to_string(c);out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
