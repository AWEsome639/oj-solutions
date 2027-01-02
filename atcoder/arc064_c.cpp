#include <bits/stdc++.h>
using namespace std;
int main(){
    long long xs,ys,xt,yt;
    if(scanf("%lld %lld %lld %lld",&xs,&ys,&xt,&yt)!=4) return 0;
    int N; scanf("%d",&N);
    vector<long long> x(N),y(N),r(N);
    for(int i=0;i<N;i++) scanf("%lld %lld %lld",&x[i],&y[i],&r[i]);
    int S=N, T=N+1, V=N+2;
    auto dw=[](double d,long long a,long long b){ double w=d-(double)a-(double)b; return w>0?w:0.0; };
    vector<double> dist(V, 1e30);
    vector<char> done(V,0);
    dist[S]=0;
    for(int it=0; it<V; it++){
        int v=-1; double bd=1e30;
        for(int i=0;i<V;i++) if(!done[i] && dist[i]<bd){ bd=dist[i]; v=i; }
        if(v<0) break;
        done[v]=1;
        if(v==T) break;
        for(int u=0;u<V;u++){
            if(done[u]) continue;
            double d;
            if(v==S){
                if(u==T){ double dx=(double)xs-xt, dy=(double)ys-yt; d=sqrt(dx*dx+dy*dy); }
                else if(u==S) continue;
                else { double dx=(double)xs-x[u], dy=(double)ys-y[u]; d=dw(sqrt(dx*dx+dy*dy), r[u], 0); }
            } else if(v==T){ continue; }
            else if(u==S){ double dx=(double)xs-x[v], dy=(double)ys-y[v]; d=dw(sqrt(dx*dx+dy*dy), r[v], 0); }
            else if(u==T){ double dx=(double)xt-x[v], dy=(double)yt-y[v]; d=dw(sqrt(dx*dx+dy*dy), r[v], 0); }
            else { double dx=(double)x[v]-x[u], dy=(double)y[v]-y[u]; d=dw(sqrt(dx*dx+dy*dy), r[v], r[u]); }
            if(dist[v]+d < dist[u]) dist[u]=dist[v]+d;
        }
    }
    printf("%.10f\n", dist[T]);
    return 0;
}
