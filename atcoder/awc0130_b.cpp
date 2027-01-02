#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;cin>>N;vector<int>p(N),q(N);
 for(int i=0;i<N;i++)cin>>p[i];
 for(int i=0;i<N;i++)cin>>q[i];
 int l=-1,r=-1;
 for(int i=0;i<N;i++)if(p[i]!=q[i]){if(l<0)l=i;r=i;}
 if(l<0){cout<<"Yes"<<endl;return 0;}
 for(int i=0;i<N;i++){
   if(i>=l&&i<=r){if(p[l+r-i]!=q[i]){cout<<"No"<<endl;return 0;}}
   else if(p[i]!=q[i]){cout<<"No"<<endl;return 0;}
 }
 cout<<"Yes"<<endl;return 0;}
