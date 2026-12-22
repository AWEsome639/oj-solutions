#include<bits/stdc++.h>
using namespace std;
int main() {
    int t; cin>>t;
    while(t--) {
        int l,c; cin>>l>>c;
        for(int i=0;i<l;i++) {
            if(l==1 || c==1) {
                for(int j=0;j<c;j++) cout<<'*';
            } else if(i==0||i==l-1) {
                for(int j=0;j<c;j++) cout<<'*';
            } else {
                cout<<'*';
                for(int j=1;j<c-1;j++) cout<<'.';
                cout<<'*';
            }
            cout<<'\n';
        }
        cout<<'\n';
    }
    return 0;
}