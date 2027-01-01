#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], mark[N], seen[N], cnt[N], num[N];
long long sum[N], ans[N];
vector<int> g[N];
vector<pair<int, int>> ask[N];
int main()
{
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (g[x].size() < g[y].size())
            swap(x, y);
        ask[x].push_back({y, i});
    }
    for (int u = 1; u <= n; ++u)
        if (!ask[u].empty())
        {
            for (int x : g[u])
                mark[x] = u;
            for (auto [v, i] : ask[u])
            {
                if (seen[v] != u)
                {
                    seen[v] = u;
                    cnt[v] = 0;
                    sum[v] = 0;
                    for (int x : g[v])
                        if (mark[x] == u)
                        {
                            ++cnt[v];
                            sum[v] += a[x];
                        }
                }
                num[i] = cnt[v];
                ans[i] = sum[v];
            }
        }
    for (int i = 1; i <= q; ++i)
        printf("%d %lld\n", num[i], ans[i]);
}
