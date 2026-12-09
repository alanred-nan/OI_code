#include <bits/stdc++.h>
using namespace std;
int n,p,inv[21000007];
void solve(){
    inv[1]=1;
    cout << 1<<"\n";
    for(int i=2;i<=n;i++){
        inv[i]=(p-p/i)*inv[p%i]%p;
        cout << inv[i] << "\n";
    }
    return ;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> n >> p;
    solve();
}