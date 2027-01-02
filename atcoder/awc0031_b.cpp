#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N,T; if(!(cin>>N>>T)) return 0;
 long long ans=0;
 for(int j=0;j<T;j++){
   long long mx1=-1,mx2=-1; int c1=0;
   for(int i=0;i<N;i++){ long long s; cin>>s;
     if(s>mx1){ mx2=mx1; mx1=s; c1=1; }
     else if(s==mx1) c1++;
     else if(s>mx2) mx2=s;
   }
   if(c1==1 && mx1>=2*mx2) ans++;
 }
 cout<<ans<<"\n"; return 0;}
