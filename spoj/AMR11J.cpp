#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
static char *_buf;static size_t _len,_pos;
static void initbuf(){size_t cap=1<<22,sz=0;_buf=(char*)malloc(cap);
    while(1){if(sz+4096>cap){cap*=2;_buf=(char*)realloc(_buf,cap);}
        size_t r=fread(_buf+sz,1,4096,stdin);if(r==0)break;sz+=r;}
    _len=sz;_pos=0;}
static bool token(std::string &out){
    while(_pos<_len&&(_buf[_pos]==' '||_buf[_pos]=='\n'||_buf[_pos]=='\r'||_buf[_pos]=='\t'))_pos++;
    if(_pos>=_len)return false;
    size_t s=_pos;
    while(_pos<_len&&!(_buf[_pos]==' '||_buf[_pos]=='\n'||_buf[_pos]=='\r'||_buf[_pos]=='\t'))_pos++;
    out.assign(_buf+s,_pos-s);
    return true;
}
int main(){
    initbuf();
    std::string tk;
    if(!token(tk))return 0;
    int T=atoi(tk.c_str());
    std::vector<int> own, vote;
    std::vector<int> cur, nxt, touched;
    for(int tc=0;tc<T;tc++){
        int R=0,C=0;
        if(!token(tk))break;R=atoi(tk.c_str());
        if(!token(tk))break;C=atoi(tk.c_str());
        std::vector<std::string> g(R);
        for(int i=0;i<R;i++){token(tk);g[i]=tk;}
        own.assign(R*C,0);
        vote.assign(R*C,0);
        cur.clear();nxt.clear();
        for(int i=0;i<R;i++)for(int j=0;j<C;j++){
            char ch=g[i][j];
            int id=i*C+j;
            if(ch=='#')own[id]=-1;
            else if(ch>='a'&&ch<='z'){own[id]=ch-'a'+1;cur.push_back(id);}
        }
        while(!cur.empty()){
            touched.clear();
            for(size_t k=0;k<cur.size();k++){
                int id=cur[k];int civ=own[id];
                int i=id/C,j=id%C;
                int nb[4];
                int cnt=0;
                if(i>0)nb[cnt++]=id-C;
                if(i+1<R)nb[cnt++]=id+C;
                if(j>0)nb[cnt++]=id-1;
                if(j+1<C)nb[cnt++]=id+1;
                for(int q=0;q<cnt;q++){
                    int u=nb[q];
                    if(own[u]!=0)continue;
                    if(vote[u]==0){vote[u]=civ;touched.push_back(u);}
                    else if(vote[u]!=civ)vote[u]=27;
                }
            }
            nxt.clear();
            for(size_t k=0;k<touched.size();k++){
                int u=touched[k];
                if(vote[u]==27){own[u]=27;vote[u]=0;}
                else{own[u]=vote[u];vote[u]=0;nxt.push_back(u);}
            }
            cur.swap(nxt);
        }
        for(int i=0;i<R;i++){
            for(int j=0;j<C;j++){
                int o=own[i*C+j];
                if(o==-1)putchar('#');
                else if(o==0)putchar('.');
                else if(o==27)putchar('*');
                else putchar('a'+o-1);
            }
            putchar('\n');
        }
        putchar('\n');
    }
    return 0;
}
