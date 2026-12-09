#include <bits/stdc++.h>
using namespace std;
int n,m,tot,cnt,oto;
int dfn[1000007],low[1000007],deg[1000007],ans[1000007],brid[1000007];
bool vis[1000007];
vector <pair<int,int> > e[1000007];
vector <int> ng[1000007];
void tarjan(int nx,int fa_ed){
    dfn[nx]=low[nx]=++tot;
    for(auto it:e[nx]){
        int tx=it.first,id=it.second;
        if(id==fa_ed) continue;
        if(!dfn[tx]){
            tarjan(tx,id);
            low[nx]=min(low[nx],low[tx]);
            if(dfn[nx]<low[tx]){
                brid[id]=1;
            }
        }else{
            low[nx]=min(low[nx],dfn[tx]);
        }
    }
}
void dfs(int nx){
    vis[nx]=1;
    ans[nx]=cnt;
    for(auto it:e[nx]){
        if(brid[it.second])continue;
        if(!vis[it.first])dfs(it.first);
    }
}
int main(){
    int l=0;
    cin >> n >> m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin >> u >> v;
        oto++;
        e[u].push_back({v,oto});
        e[v].push_back({u,oto});
    }
    for(int i=1;i<=n;i++){
        if(!dfn[i]){
            tarjan(i,-1);
        }
    }
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            cnt++;
            dfs(i);
        }
    }
    set <pair<int,int> >se;
    for(int i=1;i<=n;i++) {//缩点
        for(auto it:e[i]) {
            int tx=it.first,id=it.second;
            if(ans[i]!=ans[tx] && !se.count({ans[i],ans[tx]})){
                se.insert({ans[i],ans[tx]});
                se.insert({ans[tx],ans[i]});
                ng[ans[i]].push_back(ans[tx]);
                deg[ans[i]]++;
                deg[ans[tx]]++;
            }
        }
    }
    for(int i=1;i<=cnt;i++){
        if(deg[i]==1){
            l++;
        }
    }
    cout << (l+1)/2;
}