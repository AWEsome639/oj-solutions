#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){ll X,Y;if(!(cin>>X>>Y))return 0;int R=1000000;vector<char> ok(R+1);unordered_map<ll,int> m;m.reserve(2500000);for(int i=1;i<=R;i++){ll v=1LL*i*i,s=0,t=v;int c[10]={};while(t){c[t%10]++;t/=10;}for(int d=0;d<10;d++)s|=(ll)c[d]<<(4*d);auto it=m.find(s);if(it==m.end())m[s]=i;else{ok[i]=1;ok[it->second]=1;}}int cnt=0;for(int i=1;i<=R;i++)if(ok[i]){cnt++;if(cnt>=X&&cnt<=Y)cout<<1LL*i*i<<"\n";}return 0;}
