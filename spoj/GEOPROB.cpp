#include <bits/stdc++.h>
using namespace std;
static string dbl(string s){
    int carry=0;
    for(int i=(int)s.size()-1;i>=0;i--){
        int v=(s[i]-'0')*2+carry;
        s[i]=char('0'+v%10);
        carry=v/10;
    }
    if(carry) s.insert(s.begin(), char('0'+carry));
    return s;
}
static string subBig(string a, string b){
    int i=(int)a.size()-1, j=(int)b.size()-1, borrow=0;
    string res;
    while(i>=0){
        int x=(a[i]-'0')-borrow-(j>=0?(b[j]-'0'):0);
        if(x<0){ x+=10; borrow=1; } else borrow=0;
        res.push_back(char('0'+x));
        i--; j--;
    }
    while(res.size()>1 && res.back()=='0') res.pop_back();
    reverse(res.begin(), res.end());
    return res;
}
int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        string b,c,d;
        cin >> b >> c >> d;
        string a=dbl(c);
        a=subBig(a,b);
        a=subBig(a,d);
        // strip leading zeros
        size_t pos=a.find_first_not_of('0');
        if(pos==string::npos) a="0"; else if(pos>0) a=a.substr(pos);
        printf("%s\n", a.c_str());
    }
    return 0;
}
