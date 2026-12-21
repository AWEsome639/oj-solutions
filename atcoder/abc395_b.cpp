#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<string> g(n,string(n,'.'));for(int i=0;i<n;i++){int j=n-1-i;if(i>j)break;char c=(i%2==0)?'#':'.';for(int r=i;r<=j;r++)for(int cc=i;cc<=j;cc++)g[r][cc]=c;}for(auto&s:g)cout<<s<<"\n";return 0;}
