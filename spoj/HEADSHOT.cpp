#include <bits/stdc++.h>
using namespace std;
int main(){
    string s;
    while(cin >> s){
        int n=s.size();
        int zeros=0, ones=0, zl=0;
        for(int i=0;i<n;i++){
            if(s[i]=='0'){
                zeros++;
                if(s[(i+1)%n]=='1') zl++;
            } else ones++;
        }
        long long lhs=1LL*zl*n;
        long long rhs=1LL*ones*zeros;
        if(lhs<rhs) printf("SHOOT\n");
        else if(lhs>rhs) printf("ROTATE\n");
        else printf("EQUAL\n");
    }
    return 0;
}
