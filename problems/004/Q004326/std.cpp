#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> e[N];
int g[N], vis[N];
void build(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        for (int v : e[i])
            vis[g[v]] = i;
        while (vis[g[i]] == i)
            ++g[i];
    }
}
int x[N], y[N], cnt[N], id[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i];
        e[x[i]].push_back(y[i]);
    }
    build(n);
    int s = 0;
    for (int i = 1; i <= k; ++i)
    {
        int a;
        cin >> a;
        s ^= g[a];
        if (!cnt[a])
            id[a] = i;
        ++cnt[a];
    }
    long long ans = 0;
    int u = 0, v = 0;
    for (int i = 1; i <= m; ++i)
    {
        int a = x[i], b = y[i];
        if (!cnt[a] || (g[a] ^ g[b]) != s)
            continue;
        ans += cnt[a];
        if (!u || id[a] < u)
            u = id[a], v = i;
    }
    cout << ans << " " << u << " " << v;
}
