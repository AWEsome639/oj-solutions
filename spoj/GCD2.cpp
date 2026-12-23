#include <bits/stdc++.h>
using namespace std;
int g(int a,int b){while(b){int t=a%b;a=b;b=t;}return a;}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    while(t--){
        string a,b;
        cin>>a>>b;
        int A=stoi(a);
        if(A==0){
            int i=0;
            while(i+1<(int)b.size()&&b[i]=='0')i++;
            cout<<b.substr(i)<<"\n";
            continue;
        }
        int r=0;
        for(char c:b)r=(r*10+c-'0')%A;
        cout<<g(A,r)<<"\n";
    }
    return 0;
}
