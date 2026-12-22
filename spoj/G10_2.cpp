#include <bits/stdc++.h>
using namespace std;
string one[]={"zero","one","two","three","four","five","six","seven","eight","nine","ten","eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen"};
string ten[]={"","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};
int main() {
    int s;
    cin>>s;
    if(s<20) {
        cout<<one[s]<<endl;
    } else {
        cout<<ten[s/10];
        if(s%10) cout<<"-"<<one[s%10];
        cout<<endl;
    }
    return 0;
}