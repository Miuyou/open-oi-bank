#include <bits/stdc++.h>
using namespace std;
const int N = 20000;
const int mod = 1000000007;
int to[N][3], f[2][N], sum[N];
char a[12];
int main()
{
    int n, m, k, w = 1;
    cin >> n >> m >> k >> (a + 1);
    for (int i = 1; i <= m; ++i)
        w *= 3;
    for (int s = 0; s < w; ++s)
    {
        int d[12] = {}, e[12] = {}, t = s;
        for (int j = 1; j <= m; ++j)
        {
            d[j] = d[j - 1] + t % 3 - 1;
            t /= 3;
        }
        sum[s] = d[m];
        for (int c = 0; c < 3; ++c)
        {
            int y = 0, p = 1;
            e[0] = 1;
            for (int j = 1; j <= m; ++j)
            {
                e[j] = min({d[j] + 1, e[j - 1] + 1, d[j - 1] + (a[j] != 'A' + c)});
                y += (e[j] - e[j - 1] + 1) * p;
                p *= 3;
            }
            to[s][c] = y;
        }
    }
    int u = 0;
    f[0][w - 1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fill(f[u ^ 1], f[u ^ 1] + w, 0);
        for (int s = 0; s < w; ++s)
        {
            if (!f[u][s])
                continue;
            for (int c = 0; c < 3; ++c)
            {
                int t = to[s][c];
                f[u ^ 1][t] = (f[u ^ 1][t] + f[u][s]) % mod;
            }
        }
        u ^= 1;
    }
    int ans = 0;
    for (int s = 0; s < w; ++s)
    {
        if (n + sum[s] == k)
            ans = (ans + f[u][s]) % mod;
    }
    cout << ans;
}
