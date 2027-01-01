#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct Op
{
    char dim, type;
    int i, j, k;
} op[300005];
long long u[1505], v[1505];
int a[1505][1505];
int main()
{
    int n, m, q, x, y;
    cin >> n >> m >> q >> x >> y;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    for (int t = 1; t <= q; ++t)
    {
        auto &[d, c, i, j, k] = op[t];
        cin >> d >> c >> i;
        if (c != 'M')
            cin >> j;
        if (c != 'S')
            cin >> k;
    }
    u[x] = v[y] = 1;
    for (int t = q; t >= 1; --t)
    {
        auto [d, c, i, j, k] = op[t];
        long long *w = d == 'R' ? u : v;
        if (c == 'S')
            swap(w[i], w[j]);
        if (c == 'M')
            w[i] = w[i] * k % mod;
        if (c == 'A')
            w[j] = (w[j] + w[i] * k) % mod;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            ans = (ans + u[i] * a[i][j] % mod * v[j]) % mod;
    cout << (ans + mod) % mod;
}
