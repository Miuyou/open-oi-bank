#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 998244353;
bool e[N][N];
int h[N], d[N], f[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u][v] = 1;
        ++d[u];
        ++d[v];
    }
    for (int l = n; l >= 1; --l)
    {
        int c = 0;
        for (int r = l; r <= n; ++r)
        {
            c += e[l][r];
            h[r] += d[l] - 2 * c;
            if (h[r] > k)
                f[r] = 0;
            else if (l == r)
                f[r] = 1;
            else
                f[r] = (f[r] + f[r - 1]) % mod;
        }
    }
    cout << f[n];
}
