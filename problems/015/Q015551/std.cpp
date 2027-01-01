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
long long s[N], big[N];
int main()
{
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        total += s[i];
    }
    peel(n);
    for (int i = 1; i <= tot; ++i)
    {
        int x = ord[i], p = fa[x];
        big[p] = max(big[p], s[x]);
        s[p] += s[x];
    }
    int pos = 0;
    long long ans = total;
    for (int i = 1; i <= n; ++i)
    {
        long long t = max(big[i], total - s[i]);
        if (!pos || t < ans)
        {
            ans = t;
            pos = i;
        }
    }
    cout << ans << " " << pos;
}
