#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
int main(){int n;cin>>n;string t="indeednow";sort(t.begin(),t.end());for(int i=0;i<n;i++){string s;cin>>s;sort(s.begin(),s.end());cout<<(s==t?"YES":"NO")<<endl;}}
