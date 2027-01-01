#include <bits/stdc++.h>
using namespace std;
const int N = 1510, mod = 1000000007;
const long long inf = 1LL << 60;
int d[N], c[N];
struct node
{
    long long w;
    int cnt;
} f[N][N], g[N][N];
void add(node &a, node b, int cost)
{
    if (b.w == inf)
        return;
    b.w += cost;
    if (b.w < a.w)
        a = b;
    else if (b.w == a.w)
        a.cnt = (a.cnt + b.cnt) % mod;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> c[i];
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= k; ++j)
            f[i][j].w = g[i][j].w = inf;
    f[0][0] = g[n][0] = {0, 1};
    for (int i = 1; i <= n; ++i)
        for (int u = 0; u <= k; ++u)
            for (int x = 0; x <= 1; ++x)
            {
                int v = u + x - d[i];
                if (v >= 0 && v <= k)
                    add(f[i][v], f[i - 1][u], x * c[i]);
            }
    for (int i = n; i >= 1; --i)
        for (int u = 0; u <= k; ++u)
            for (int x = 0; x <= 1; ++x)
            {
                int v = u + x - d[i];
                if (v >= 0 && v <= k)
                    add(g[i - 1][u], g[i][v], x * c[i]);
            }
    for (int i = 1; i <= n; ++i)
    {
        long long ans = 0;
        for (int u = 0; u <= k; ++u)
        {
            int v = u + 1 - d[i];
            if (v > k)
                continue;
            if (f[i - 1][u].w + c[i] + g[i][v].w == f[n][0].w)
                ans = (ans + 1LL * f[i - 1][u].cnt * g[i][v].cnt) % mod;
        }
        cout << ans << " ";
    }
}
