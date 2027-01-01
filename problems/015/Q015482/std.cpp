#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], c[N], fa[N], sz[N], best[N], other[N], key[N];
map<int, int> val[N];
int findRoot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findRoot(fa[x]);
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 2; i <= n; ++i)
        if (c[i] == c[p[i]])
        {
            int x = findRoot(i), y = findRoot(p[i]);
            if (sz[x] < sz[y])
                swap(x, y);
            fa[y] = x;
            sz[x] += sz[y];
        }
    for (int i = 2; i <= n; ++i)
        if (c[i] != c[p[i]])
        {
            int x = p[i];
            val[x][c[i]] += sz[findRoot(i)];
            val[i][c[x]] += sz[findRoot(x)];
        }
    for (int i = 1; i <= n; ++i)
    {
        for (auto [t, v] : val[i])
        {
            if (v > best[i])
            {
                other[i] = best[i];
                best[i] = v;
                key[i] = t;
            }
            else
                other[i] = max(other[i], v);
        }
    }
    int ans = 2;
    for (int i = 2; i <= n; ++i)
    {
        int u = i, v = p[i];
        if (val[u].size() > val[v].size())
            swap(u, v);
        ans = max(ans, 2 + (key[v] == c[u] ? other[v] : best[v]));
        for (auto [t, w] : val[u])
            if (t != c[v])
            {
                auto it = val[v].find(t);
                int z = it == val[v].end() ? 0 : it->second;
                ans = max(ans, 2 + w + z);
            }
    }
    cout << ans;
}
