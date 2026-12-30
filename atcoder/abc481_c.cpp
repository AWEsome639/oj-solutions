#include <cstdio>
#include <map>
#include <string>
int main(){
    int q; if(scanf("%d",&q)!=1) return 0;
    std::map<std::string,int> id; int nxt=1; char buf[32];
    for(int i=0;i<q;i++){
        if(scanf("%31s",buf)!=1) return 0;
        std::string s(buf);
        auto it=id.find(s);
        if(it==id.end()){ id[s]=nxt; printf("%d\n",nxt); nxt++; }
        else printf("%d\n",it->second);
    }
    return 0;
}
