#include<bits/stdc++.h>
using namespace std;
int main(){
    int t; cin>>t;
    while(t--){
        int n; string s;
        cin>>n>>s;
        int ans=0, three=0;
        for(int i=0;i<n;i++) if(s[i]=='.') ans++;
        for(int i=0;i+2<n;i++) if(s[i]=='.'&&s[i+1]=='.'&&s[i+2]=='.') three=1;
        if(three) cout<<2<<"\n";
        else cout<<ans<<"\n";
    }
}