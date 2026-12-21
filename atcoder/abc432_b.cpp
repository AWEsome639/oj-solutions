#include <bits/stdc++.h>
using namespace std;
int main(){string s;cin>>s;sort(s.begin(),s.end());int k=0,n=s.size();while(k<n&&s[k]=='0')k++;string t;t+=s[k];for(int i=0;i<n;i++)if(i!=k)t+=s[i];cout<<t<<"\n";return 0;}
