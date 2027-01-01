#include <bits/stdc++.h>
using namespace std;
const int N = 355;
const long long neg = -4000000000000000000LL;
int n, k, p[N], sz[N];
long long a[N], f[N][N], g[N];
vector<int> v[N];
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    for (int u = n; u >= 1; --u)
    {
        fill(f[u], f[u] + k + 1, neg);
        f[u][1] = a[u];
        sz[u] = 1;
        for (int x : v[u])
        {
            copy(f[u], f[u] + k + 1, g);
            for (int i = 1; i <= min(k, sz[u]); ++i)
                for (int j = 1; j <= min(k - i, sz[x]); ++j)
                    g[i + j] = max(g[i + j], f[u][i] + f[x][j]);
            copy(g, g + k + 1, f[u]);
            sz[u] += sz[x];
        }
    }
    cout << f[1][k] << '\n';
}
