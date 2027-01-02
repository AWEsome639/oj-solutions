#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N,K;cin>>N>>K;vector<int>a(N);
 for(int i=0;i<N;i++)cin>>a[i];
 sort(a.begin(),a.end(),greater<int>());
 int th=a[K-1];int c=0;for(int i=0;i<N;i++)if(a[i]>=th)c++;
 cout<<c<<endl;return 0;}
