#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=500007,M=2000007;
const ll mod=1e9+7;
int n,m;
vector<pair<int,int>> e[N];
vector<int> ng[N];
int dfn[N],low[N],timer,bcc_cnt;
bool bridge[M],vis[N];
int id[N],iid,v,ed;
ll s_cnt[N],e_cnt[N];
ll pw2[M];
void tarjan(int u,int fa_edge){//边双缩点
    dfn[u]=low[u]=++timer;
    for(auto it:e[u]){
        int v=it.first,ed=it.second;
        if (ed==fa_edge) continue;
        if(!dfn[v]){
            tarjan(v,ed);
            low[u]=min(low[u],low[v]);
            if(low[v]>dfn[u])bridge[ed]=true;
        }else{
            low[u]=min(low[u],dfn[v]);
        }
    }
}

void dfs_dcc(int u){//去桥
    vis[u]=1;
    id[u]=iid;
    s_cnt[iid]++;
    for(auto it:e[u]){
        int v=it.first,ed=it.second;
        if(bridge[ed])continue;
        if(!id[v])dfs_dcc(v);
    }
}

ll dp[N][2],sub_e[N];

void dfs_dp(int u,int fa){//DPDPDP
    dp[u][0]=pw2[e_cnt[u]];//dp[u][0]=2^e[u]   no军营->建不建无所谓+node都不选
    dp[u][1]=(pw2[s_cnt[u]+e_cnt[u]]-pw2[e_cnt[u]]+mod)%mod;
    //dp[u][1]=2^(s[u]+e[u])-2^e[u]
    //        =所有方案数     -一个军营都不造，只选边的方案数
    sub_e[u]=e_cnt[u];
    for(auto v:ng[u]){
        if(v==fa)continue;
        dfs_dp(v,u);
        sub_e[u]+=sub_e[v]+1;//dfs 统计边数
        ll g0=2*dp[v][0]%mod; //2*  : 那条u-v边选不选无所谓
        ll g1=dp[v][1];
        dp[u][1]=(dp[u][0]*g1+dp[u][1]*((g0+g1)%mod))%mod;
        //dp[u][1]=dp[u][0]  * dp[v][1]     +  dp[u][1]   * (2*dp[v][0]+dp[v][1])
        //        =本来no军营 * v-subtr有军营 +  本来have军营 * v-substr有没有无所谓
        dp[u][0]=dp[u][0]*g0%mod;
        //      =本来没有*子树也不能有
    }
}
/* dp definition:
dp[u][0]-> u.subtree no军营时方案数
dp[u][1]-> u.subtree have军营时 && u与军营可以通过已守护的边连通 的方案数
sub_e[u]-> u.subtree.边数 (即包括 e-dcc 内部边和桥边
*/
int main() {
    cin >> n >> m;
    int oto=0;
    for(int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        e[u].push_back({v,oto});
        e[v].push_back({u,oto});
        oto++;
    }
    for(int i=1;i<=n;i++){//找桥
        if(!dfn[i]){
            tarjan(i,-1);
        }
    }
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            ++iid;
            dfs_dcc(i);
        }
    }
    for(int u=1;u<=n;u++){//统计e_cnt[i],第i个e-dcc边数
        for(auto it:e[u]){
            int v=it.first,id_=it.second;
            if(!bridge[id_]&&id[u]==id[v]&&u<v){
                e_cnt[id[u]]++;
            }
        }
    }
    for(int u=1;u<=n;u++){//建树
        for(auto it:e[u]){
            int v=it.first,id_=it.second;
            if(bridge[id_]&&u<v){
                int a=id[u],b=id[v];
                ng[a].push_back(b);
                ng[b].push_back(a);
            }
        }
    }
    pw2[0]=1;//预处理2^n
    for(int i=1;i<=n+m+7;i++){
        pw2[i]=pw2[i-1]*2%mod;
    }
    dfs_dp(1, 0);//dp
    ll ans = dp[1][1];//根肯定合法->加入方案数
    for(int u=1;u<=n;u++){
        ans=(ans+dp[u][1]*pw2[sub_e[1]-sub_e[u]-1]%mod)%mod;
        //      +dp[u][1]*2^(sub[1]-sub[u]-1)
        //      +subtr内强制合法 * substr外随便你
        /*为什么不重不漏？
            每个合法方案(即建造+看守完的子图)，其“树”有唯一的根r（很显然树的连通子图一定是树）
            若 r==1 ->dp[1][1]。
            若 r!=1 ->设 u = r，则 u 的父侧全无军营 <- 桥 fa(u)—u 不看守 <- if u 会与父侧连通 then 虚树根会上移！！！。
            so u 子树内方案数正是 dp[u][1]（因为 dp[u][1] 要求军营与 u 连通，即 u 在虚树中）。子树外非父亲桥边任意。唯一对应。
            所以每个方案恰好被统计一次。
            QED!!!
        */
    }
    cout << ans%mod;//happy!

}