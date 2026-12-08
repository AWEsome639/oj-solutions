#include <cstdio>
#include <string>
#include <cctype>
using namespace std;
typedef long long ll;
ll parse(const string&s, int&i){
    ll pos=0;
    while(i<(int)s.size() && s[i]!=']'){
        if(isspace((unsigned char)s[i])){ i++; continue; }
        string w;
        while(i<(int)s.size() && isalpha((unsigned char)s[i])) w+=s[i++];
        if(w=="FD"||w=="BK"){
            while(i<(int)s.size() && !isdigit((unsigned char)s[i])) i++;
            ll n=0; while(i<(int)s.size() && isdigit((unsigned char)s[i])) n=n*10+(s[i++]-'0');
            pos += (w=="FD"? n : -n);
        } else if(w=="REPEAT"){
            while(i<(int)s.size() && !isdigit((unsigned char)s[i])) i++;
            ll n=0; while(i<(int)s.size() && isdigit((unsigned char)s[i])) n=n*10+(s[i++]-'0');
            while(i<(int)s.size() && s[i]!='[') i++;
            i++;   // 跳过 '['
            ll sub=parse(s,i);
            i++;   // 跳过 ']'
            pos += n*sub;
        }
    }
    return pos;
}
int main(){
    char buf[100005];
    if(fgets(buf,sizeof(buf),stdin)==nullptr)return 0;
    string s=buf;
    int i=0;
    ll p=parse(s,i);
    printf("%lld\n", p<0?-p:p);
    return 0;
}
