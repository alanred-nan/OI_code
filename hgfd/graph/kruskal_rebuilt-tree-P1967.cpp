#include <bits/stdc++.h>
using namespace std;
int n,m,q;
struct ed{
    int u,v,w;
};
bool cmp(ed a,ed b){
    return a.w>b.w;
}
int tot;
ed eg[50007];
int fa[50007],val[50007],dep[50007],up[21][50007];
int find(int x){
    if(fa[x]==x)return x;
    return fa[x]=find(fa[x]);
}
void kruskal(){
    for(int i=1;i<=n;i++) val[i]=INT_MAX;
    for(int i=1;i<=m;i++){
        int x=find(eg[i].u),y=find(eg[i].v);
        if(x==y) continue;
        tot++;
        val[tot]=eg[i].w;
        up[0][x]=up[0][y]=tot;
        fa[x]=fa[y]=tot;
    }
    for(int i=1;i<=tot;i++){
        if(find(i)==i){
            up[0][i]=0;
        }

    }
}
int lca(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    int differ=dep[u]-dep[v];
    for(int i=0;differ;i++,differ>>=1){
        if(differ&1){
            u=up[i][u];
        }
    }
    if(u==v) return u;
    for(int i=20-1;i>=0;i--){
        if(up[i][u]!=up[i][v]){
            u=up[i][u];
            v=up[i][v];
        }
    }
    return up[0][u];
}
int main(){
    cin >> n >> m;
    tot=n;
    for(int i=1;i<=m;i++){
        cin >> eg[i].u >> eg[i].v >> eg[i].w;
    }
    sort(eg+1,eg+m+1,cmp);
    for(int i=1;i<=2*n;i++) fa[i]=i;
    kruskal();
    for(int i=1;i<20;i++) up[i][0]=0;
    dep[0]=0;
    for(int i=tot;i>=1;i--){
        int ance=up[0][i];
        dep[i]=dep[ance]+1;
        for(int j=1;j<20;j++){
            up[j][i]=up[j-1][up[j-1][i]];
        }
    }
    cin >> q;
    while(q--){
        int x,y;
        cin >> x >> y;
        if(find(x)!=find(y)){
            cout << -1 << endl;
            continue;
        }
        cout << val[lca(x,y)] << endl;
    }
}