#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int deg[N], fa[N], ord[N], tot;
vector<int> g[N];
void peel(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        ++deg[u];
        ++deg[v];
    }
    for (int i = 1; i <= n; ++i)
        if (deg[i] == 1)
            ord[++tot] = i;
    for (int i = 1; i <= tot; ++i)
    {
        int x = ord[i];
        deg[x] = 0;
        for (int y : g[x])
            if (deg[y])
            {
                fa[x] = y;
                if (--deg[y] == 1)
                    ord[++tot] = y;
            }
    }
}
int id[N], d[N];
void forbid(int l, int r)
{
    ++d[l];
    --d[r];
}
int main()
{
    int n, q;
    cin >> n >> q;
    peel(n);
    int start = 1;
    while (!deg[start])
        ++start;
    int x = start, last = 0, k = 0;
    do
    {
        id[x] = k++;
        int y = 0;
        for (int v : g[x])
            if (deg[v] && v != last)
            {
                y = v;
                break;
            }
        last = x;
        x = y;
    } while (x != start);
    for (int i = tot; i >= 1; --i)
    {
        int v = ord[i];
        id[v] = id[fa[v]];
    }
    while (q--)
    {
        int u, v;
        cin >> u >> v;
        int a = id[u], b = id[v];
        if (a > b)
            swap(a, b);
        if (a == b)
            continue;
        if (2 * (b - a) < k)
            forbid(a, b);
        if (2 * (b - a) > k)
        {
            forbid(0, a);
            forbid(b, k);
        }
    }
    int ans = 0, cnt = 0;
    for (int i = 0; i < k; ++i)
    {
        cnt += d[i];
        if (!cnt)
            ++ans;
    }
    cout << ans;
}
