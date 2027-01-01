#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
int c[N];
vector<pair<int, int>> g[N], big[N];
map<int, long long> sum[N];
long long get(int x, int y)
{
    auto it = sum[x].find(y);
    return it == sum[x].end() ? 0 : it->second;
}
int main()
{
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &c[i]);
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        if (c[u] == c[v])
            ans += w;
    }
    int b = sqrt(2 * m);
    for (int i = 1; i <= n; ++i)
        for (auto [j, w] : g[i])
            if ((int)g[j].size() > b)
            {
                big[i].push_back({j, w});
                sum[j][c[i]] += w;
            }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (c[x] != y)
        {
            if ((int)g[x].size() > b)
                ans += get(x, y) - get(x, c[x]);
            else
                for (auto [i, w] : g[x])
                    ans += w * ((c[i] == y) - (c[i] == c[x]));
            for (auto [i, w] : big[x])
            {
                if (!(sum[i][c[x]] -= w))
                    sum[i].erase(c[x]);
                sum[i][y] += w;
            }
            c[x] = y;
        }
        printf("%lld\n", ans);
    }
}
