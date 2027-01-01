#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], h[N], s, tot;
long long ans;
vector<int> e[N], pos[N];
void dfs(int u, int p)
{
    for (int v : e[u])
        if (v != p)
        {
            dfs(v, u);
            h[u] = max(h[u], h[v] + 1);
        }
    if (a[u] & 1)
        s ^= h[u];
}
void work(int u, int p)
{
    int l = ++tot;
    pos[h[u]].push_back(l);
    for (int v : e[u])
        if (v != p)
            work(v, u);
    int k = s ^ h[u];
    if (k >= h[u])
        return;
    auto &v = pos[k];
    ans += 1LL * a[u] * (v.end() - upper_bound(v.begin(), v.end(), l));
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    work(1, 0);
    cout << ans;
}
