#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, u[N], v[N], deg[N];
void read()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &u[i], &v[i]);
        ++deg[u[i]];
        ++deg[v[i]];
    }
    for (int i = 1; i <= m; ++i)
        if (make_pair(deg[u[i]], u[i]) > make_pair(deg[v[i]], v[i]))
            swap(u[i], v[i]);
}
long long choose(int x)
{
    return 1LL * x * (x - 1) / 2;
}
int mark[N], node[N], edge[N];
vector<pair<int, int>> g[N];
int main()
{
    read();
    for (int i = 1; i <= m; ++i)
        g[u[i]].push_back({v[i], i});
    for (int i = 1; i <= n; ++i)
    {
        for (auto [j, e] : g[i])
            mark[j] = e;
        for (auto [j, e] : g[i])
            for (auto [k, f] : g[j])
                if (mark[k])
                {
                    ++node[i];
                    ++node[j];
                    ++node[k];
                    ++edge[e];
                    ++edge[f];
                    ++edge[mark[k]];
                }
        for (auto [j, e] : g[i])
            mark[j] = 0;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += choose(node[i]);
    for (int i = 1; i <= m; ++i)
        ans -= 2 * choose(edge[i]);
    cout << ans;
}
