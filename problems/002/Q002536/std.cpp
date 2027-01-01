#include <bits/stdc++.h>
using namespace std;
int n, p[20], deg[20], ban[20], g[20], ans;
bool cmp(int x, int y)
{
    return deg[x] > deg[y];
}
void dfs(int i, int k)
{
    if (k >= ans)
        return;
    if (i == n)
    {
        ans = k;
        return;
    }
    int x = p[i];
    for (int j = 0; j < k; ++j)
    {
        if (g[j] & ban[x])
            continue;
        g[j] |= 1 << x;
        dfs(i + 1, k);
        g[j] ^= 1 << x;
    }
    g[k] = 1 << x;
    dfs(i + 1, k + 1);
    g[k] = 0;
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        p[i] = i;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        ban[u] |= 1 << v;
        ban[v] |= 1 << u;
        deg[u]++;
        deg[v]++;
    }
    sort(p, p + n, cmp);
    ans = n;
    dfs(0, 0);
    cout << ans;
}
