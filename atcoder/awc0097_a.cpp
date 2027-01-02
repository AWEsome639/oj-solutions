#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int N; long long W; if(!(cin>>N>>W)) return 0;
 long long used=-1, shelves=0;
 for(int i=0;i<N;i++){ long long L; cin>>L;
   if(used<0){ shelves++; used=L; }
   else if(used+1+L<=W){ used=used+1+L; }
   else { shelves++; used=L; }
 }
 cout<<shelves<<"\n"; return 0;}
