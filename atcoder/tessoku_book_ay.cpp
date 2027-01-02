#include <bits/stdc++.h>
int main(){int Q;if(scanf("%d",&Q)!=1)return 0;std::vector<std::string> st;char buf[64];
while(Q--){int t;scanf("%d",&t);
 if(t==1){scanf("%s",buf);st.push_back(std::string(buf));}
 else if(t==2){printf("%s\n",st.back().c_str());}
 else st.pop_back();
}
return 0;}
