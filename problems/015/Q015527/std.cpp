#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int deg[N], ord[N];
vector<int> g[N];
void topo(int n)
{
    int t = 0;
    for (int i = 1; i <= n; ++i)
        if (deg[i] == 0)
            ord[++t] = i;
    for (int i = 1; i <= t; ++i)
    {
        for (int v : g[ord[i]])
            if (--deg[v] == 0)
                ord[++t] = v;
    }
}
const int mod = 1000000007;
int c[N], a[30], f[N][26];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= k; ++i)
        cin >> a[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        ++deg[v];
    }
    topo(n);
    f[1][c[1] == a[1]] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = ord[i];
        for (int y : g[x])
        {
            for (int j = 0; j <= k; ++j)
            {
                int t = j + (j < k && c[y] == a[j + 1]);
                f[y][t] = (f[y][t] + f[x][j]) % mod;
            }
        }
    }
    cout << f[n][k];
}
