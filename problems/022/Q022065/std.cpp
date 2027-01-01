#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<pair<int, int>> rule[N];
int a[N], g[N], seen[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
        cin >> a[i];
    while (m--)
    {
        int u, x, y;
        cin >> u >> x >> y;
        rule[u].push_back({x, y});
    }
    for (int u = 1; u <= n; ++u)
    {
        int d = rule[u].size();
        for (auto [x, y] : rule[u])
        {
            int t = g[x] ^ g[y];
            if (t <= d)
                seen[t] = u;
        }
        while (seen[g[u]] == u)
            ++g[u];
    }
    int s = 0;
    for (int i = 1; i <= k; ++i)
        s ^= g[a[i]];
    int cnt = 0, pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (g[i] == s)
        {
            if (!pos)
                pos = i;
            ++cnt;
        }
    }
    cout << cnt << " " << pos;
}
