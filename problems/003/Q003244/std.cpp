#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007, N = 300005;
struct Edge
{
    int i, j, w;
} a[N];
long long x[N], y[N], z[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        scanf("%lld", &x[i]);
    for (int k = 1; k <= q; ++k)
    {
        auto &[i, j, w] = a[k];
        scanf("%d%d%d", &i, &j, &w);
        y[i] = (y[i] + w * x[j]) % mod;
    }
    for (int k = 1; k <= q; ++k)
    {
        auto [i, j, w] = a[k];
        z[j] = (z[j] + w * y[i]) % mod;
    }
    for (int j = 1; j <= m; ++j)
        printf("%lld%c", (z[j] + mod) % mod, j == m ? '\n' : ' ');
}
