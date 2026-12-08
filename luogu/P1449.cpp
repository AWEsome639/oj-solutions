#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int main(){
    static char s[105];
    if(scanf("%s",s)!=1)return 0;
    vector<ll> st;
    ll cur=0; bool have=false;
    for(int i=0;s[i];i++){
        char c=s[i];
        if(c>='0'&&c<='9'){ cur=cur*10+(c-'0'); have=true; }
        else if(c=='.'){ if(have){ st.push_back(cur); cur=0; have=false; } }
        else if(c=='@') break;
        else {
            // 运算符：+-*/
            ll b=st.back(); st.pop_back();
            ll a=st.back(); st.pop_back();
            ll r=0;
            if(c=='+') r=a+b;
            else if(c=='-') r=a-b;
            else if(c=='*') r=a*b;
            else r=a/b;
            st.push_back(r);
        }
    }
    printf("%lld\n", st.empty()? 0 : st.back());
    return 0;
}
