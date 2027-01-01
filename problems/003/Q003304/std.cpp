#include <bits/stdc++.h>
using namespace std;
const int N = 310;
long long a[N], f[N][N], g[N][N];
long long cost(int x, int y, int z)
{
    return max({a[x], a[y], a[z]});
}
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int len = 2; len < n; ++len)
    {
        for (int l = 2; l + len <= n; ++l)
        {
            int r = l + len;
            f[l][r] = 1LL << 60;
            for (int k = l + 1; k < r; ++k)
                f[l][r] = min(f[l][r], f[l][k] + f[k][r] + cost(l, k, r));
        }
    }
    memset(g, 0x3f, sizeof g);
    g[2][0] = 0;
    for (int r = 3; r <= n; ++r)
    {
        for (int j = 1; j <= min(t, r - 2); ++j)
        {
            for (int k = 2; k < r; ++k)
                g[r][j] = min(g[r][j], g[k][j - 1] + f[k][r] + cost(1, k, r));
        }
    }
    cout << g[n][t];
}
