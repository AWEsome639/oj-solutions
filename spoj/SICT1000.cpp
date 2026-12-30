#include <cstdio>
#include <string>
#include <algorithm>
#include <iostream>
using namespace std;
static string addStr(const string&a,const string&b){
    string r; int i=(int)a.size()-1, j=(int)b.size()-1, c=0;
    while(i>=0||j>=0||c){
        int s=c; if(i>=0) s+=a[i]-'0'; if(j>=0) s+=b[j]-'0';
        r.push_back('0'+s%10); c=s/10; i--; j--;
    }
    reverse(r.begin(),r.end());
    return r;
}
static int cmpStr(const string&a,const string&b){
    string x=a,y=b;
    size_t p=x.find_first_not_of('0'); x = p==string::npos? "0":x.substr(p);
    p=y.find_first_not_of('0'); y = p==string::npos? "0":y.substr(p);
    if(x.size()!=y.size()) return x.size()<y.size()?-1:1;
    if(x==y) return 0;
    return x<y?-1:1;
}
static string subStr(const string&a,const string&b){ // a>=b
    string r; int i=(int)a.size()-1,j=(int)b.size()-1,c=0;
    while(i>=0){
        int s=(a[i]-'0')-c-(j>=0?b[j]-'0':0);
        if(s<0){ s+=10; c=1; } else c=0;
        r.push_back('0'+s); i--; j--;
    }
    while(r.size()>1 && r.back()=='0') r.pop_back();
    reverse(r.begin(),r.end());
    return r;
}
int main(){
    string sa,sb; if(!(cin>>sa>>sb)) return 0;
    int na=0,nb=0;
    if(sa[0]=='-'){ na=1; sa=sa.substr(1); }
    if(sb[0]=='-'){ nb=1; sb=sb.substr(1); }
    string res;
    if(na==nb){ res=addStr(sa,sb); if(na) res="-"+res; }
    else {
        int c=cmpStr(sa,sb);
        if(c==0) res="0";
        else if(c>0) res=cmpStr(sa,sb)>0? (na? "-"+subStr(sa,sb) : subStr(sa,sb)) : "";
        if(c<0) res = nb? "-"+subStr(sb,sa) : subStr(sb,sa);
        if(c>0) res = na? "-"+subStr(sa,sb) : subStr(sa,sb);
    }
    printf("%s\n", res.c_str());
    return 0;
}
