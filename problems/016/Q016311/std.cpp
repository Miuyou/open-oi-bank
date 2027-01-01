#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> e[N];
int n, d[N], sz[N], tot, cnt, ans = N;
void dfs(int u, int fa)
{
    sz[u] = 1;
    int rem = tot - (d[u] > 2), mx = 0;
    for (int v : e[u])
    {
        if (d[v] == 3)
            --rem;
        if (v == fa)
            continue;
        dfs(v, u);
        sz[u] += sz[v];
        mx = max(mx, sz[v]);
    }
    mx = max(mx, n - sz[u]);
    if (!rem)
    {
        ++cnt;
        ans = min(ans, mx);
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
        ++d[u];
        ++d[v];
    }
    for (int i = 1; i <= n; ++i)
        tot += d[i] > 2;
    dfs(1, 0);
    cout << cnt << " " << (cnt ? ans : -1);
}
