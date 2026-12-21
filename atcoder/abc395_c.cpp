#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;vector<int> last(1000001,-1);int ans=INT_MAX;for(int i=0;i<n;i++){int a;cin>>a;if(last[a]>=0)ans=min(ans,i-last[a]+1);last[a]=i;}cout<<(ans==INT_MAX?-1:ans)<<"\n";return 0;}
