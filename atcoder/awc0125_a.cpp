#include <cstdio>
#include <iostream>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll D,S;cin>>N>>D>>S;
 ll sum=0;
 for(int i=0;i<N;i++){ll t;cin>>t;sum+=t;}
 ll left=S-1,right=N-S;
 ll extra=left<right?left:right;
 ll travel=((ll)(N-1)+extra)*D;
 cout<<sum+travel<<endl;return 0;}
