#include <cstdio>
#include <string>
#include <cctype>
using namespace std;
int main(){
    char wbuf[128];
    if(fgets(wbuf,sizeof(wbuf),stdin)==nullptr)return 0;
    string w=wbuf;
    while(!w.empty() && (w.back()=='\n'||w.back()=='\r')) w.pop_back();
    char tbuf[1100005];
    if(fgets(tbuf,sizeof(tbuf),stdin)==nullptr){ printf("-1\n"); return 0; }
    string t=tbuf;
    while(!t.empty() && (t.back()=='\n'||t.back()=='\r')) t.pop_back();
    for(char &c:w) c=tolower(c);
    for(char &c:t) c=tolower(c);
    int cnt=0, first=-1;
    size_t n=w.size();
    for(size_t i=0;i+n<=t.size();i++){
        if(t.compare(i,n,w)==0){
            bool leftOk = (i==0) || (t[i-1]==' ');
            bool rightOk = (i+n==t.size()) || (t[i+n]==' ');
            if(leftOk&&rightOk){
                cnt++;
                if(first<0) first=(int)i;
            }
        }
    }
    if(cnt==0) printf("-1\n");
    else printf("%d %d\n", cnt, first);
    return 0;
}
