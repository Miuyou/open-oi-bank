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
long long c[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
    }
    build(n);
    int d = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++c[g[i]];
        d = max(d, g[i]);
    }
    long long ans = c[0] * (c[0] - 1) * (c[0] - 2) / 6;
    for (int x = 1; x <= d; ++x)
    {
        ans += c[0] * c[x] * (c[x] - 1) / 2;
        for (int y = x + 1; y <= d; ++y)
        {
            int z = x ^ y;
            if (z > y && z <= d)
                ans += c[x] * c[y] * c[z];
        }
    }
    cout << ans;
}
