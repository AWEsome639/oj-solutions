#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll decode(const string& s){
    ll v=0;
    for(size_t i=0;i+1<s.size();i+=2){
        int cnt=s[i]-'0';
        int dig=s[i+1]-'0';
        for(int k=0;k<cnt;k++) v=v*10+dig;
    }
    return v;
}
static string encode(ll v){
    string d=to_string(v);
    string res;
    int n=d.size();
    for(int i=0;i<n;){
        int j=i;
        while(j<n && d[j]==d[i]) j++;
        int len=j-i;
        while(len>9){
            res.push_back('9');
            res.push_back(d[i]);
            len-=9;
        }
        if(len>0){
            res.push_back(char('0'+len));
            res.push_back(d[i]);
        }
        i=j;
    }
    return res;
}
int main(){
    string line;
    while(getline(cin,line)){
        if(line.empty()) continue;
        stringstream ss(line);
        string a, op, b;
        ss>>a>>op>>b;
        if(a.empty()||b.empty()) continue;
        ll x=decode(a), y=decode(b);
        ll r=0;
        if(op=="+") r=x+y;
        else if(op=="-") r=x-y;
        else if(op=="*") r=x*y;
        else if(op=="/") r=x/y;
        printf("%s %s %s = %s\n", a.c_str(), op.c_str(), b.c_str(), encode(r).c_str());
    }
    return 0;
}
