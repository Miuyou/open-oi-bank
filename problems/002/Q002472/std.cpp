#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> a[N];
vector<pair<int, int>> g[N];
int id[N], c[N];
int main()
{
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &c[i]);
        a[c[i]].push_back(i);
        id[i] = i;
    }
    long long ans = 0;
    while (m--)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        if (c[u] != c[v])
            ans += w;
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x != y)
        {
            if (a[id[x]].size() > a[id[y]].size())
                swap(id[x], id[y]);
            int u = id[x], v = id[y];
            for (int i : a[u])
                for (auto [j, w] : g[i])
                    if (c[j] == v)
                        ans -= w;
            for (int i : a[u])
            {
                a[v].push_back(i);
                c[i] = v;
            }
            vector<int>().swap(a[u]);
        }
        printf("%lld\n", ans);
    }
}
