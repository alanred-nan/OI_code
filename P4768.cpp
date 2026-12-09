#include <bits/stdc++.h>
using namespace std;
int n,m,q,k,s,v,p,tot;
int lastans=0;
struct ed{
    int u,v,l,a;
};
struct f{
    int to,w;
    bool operator>(const f &other)const{
        return w>other.w;
    }
};
struct node{
    int id,w;
};
bool cmp(ed x,ed y){
    return x.a>y.a;
};
ed e[1000007];
vector <node> g[1000007];
priority_queue <f,vector<f>,greater<f> > pq;
int fa[1000007],dis[1000007],val[1000007],fe[1000007][21];
bool vis[1000007];
int find(int x){
    if(fa[x]==x) return x;
    return fa[x]=find(fa[x]);
}
void kruskal(){
    for(int i=1;i<=2*n;i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        int ru=find(e[i].u),rv=find(e[i].v);
        if(ru==rv) continue;
        fa[ru]=fa[rv]=++tot;
        val[tot]=e[i].a;
        dis[tot]=min(dis[ru],dis[rv]);
        fe[ru][0]=fe[rv][0]=tot;
    }
    for(int i=1;i<=20;i++){
        for(int j=1;j<=tot;j++){
            fe[j][i]=fe[fe[j][i-1]][i-1];
        }
    }
    return;
}
void dijkstra(int st){
    while(pq.size())pq.pop();
    memset(dis,0x3f,sizeof(dis));
    memset(vis,0,sizeof(vis));
    dis[st]=0;
    pq.push({st,0});
    while(pq.size()){
        int u=pq.top().to;
        pq.pop();
        if(vis[u]) continue;
        vis[u]=1;
        for(auto it:g[u]){
            int v=it.id;
            if(vis[v]) continue;
            if(dis[v]>dis[u]+it.w){
                dis[v]=dis[u]+it.w;
                pq.push({v,dis[v]});
            }
        }
    }
}
int main(){
    int t;
    cin >> t;
    while(t--){
        lastans = 0;
        memset(fe,0,sizeof(fe));
        cin >> n >> m;
        for(int i=1;i<=n;i++)g[i].clear();
        tot=n;
        for(int i=1;i<=m;i++){
            int u,v,l,a;
            cin >> u >> v >> l >> a;
            e[i].u=u;
            e[i].v=v;
            e[i].l=l;
            e[i].a=a;
            g[u].push_back({v,l});
            g[v].push_back({u,l});
        }
        sort(e+1,e+1+m,cmp);
        dijkstra(1);
        kruskal();
        cin >> q >> k >> s;
        for(int i=1;i<=q;i++){
            int v0,p0;
            cin >> v0 >> p0;
            v=(v0+k*lastans-1)%n+1;
            p=(p0+k*lastans)%(s+1);
            for(int i=20;i>=0;i--){
                if(fe[v][i]&&val[fe[v][i]]>p){
                    v=fe[v][i];
                }
            }
            lastans=dis[v];
            cout << lastans << "\n";
        }
    }
}
