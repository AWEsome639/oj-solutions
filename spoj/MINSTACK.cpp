#include <cstdio>
#include <vector>
#include <cstring>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    std::vector<long long> st, mn;
    st.reserve(n+1); mn.reserve(n+1);
    char op[16];
    for(int i=0;i<n;++i){
        scanf("%s", op);
        if(op[1]=='U'){           /* PUSH */
            long long v; scanf("%lld",&v);
            st.push_back(v);
            mn.push_back(mn.empty() ? v : (v < mn.back() ? v : mn.back()));
        } else if(op[1]=='O'){    /* POP */
            if(st.empty()) puts("EMPTY");
            else { st.pop_back(); mn.pop_back(); }
        } else {                  /* MIN */
            if(st.empty()) puts("EMPTY");
            else printf("%lld\n", mn.back());
        }
    }
    return 0;
}
