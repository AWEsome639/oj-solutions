#include <bits/stdc++.h>
using namespace std;
int main(){int N;cin>>N;vector<char>seen(101,0);int c=0;long long s=0;
 for(int i=0;i<N;i++){int x;cin>>x;if(!seen[x]){seen[x]=1;c++;s+=x;}}
 cout<<c<<" "<<s<<endl;return 0;}
