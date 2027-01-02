#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int N;ll M,A;cin>>N>>M>>A;ll p=M;ll cnt=0;
 for(int i=0;i<N;i++){ll h;cin>>h;
  if(h<=A)continue;
  if(p<h){cout<<-1<<endl;return 0;}
  p/=2;cnt++;
 }
 cout<<cnt<<endl;return 0;}
