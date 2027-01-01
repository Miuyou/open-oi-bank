#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 12;
const int mod = 1000000007;
int f[2][N], to[N][3];
char a[1005], b[15];
int main()
{
    int n, m, k;
    cin >> n >> m >> k >> (a + 1) >> (b + 1);
    for (int s = 0; s < (1 << m); ++s)
    {
        int d[15] = {}, e[15] = {};
        for (int j = 1; j <= m; ++j)
            d[j] = d[j - 1] + (s >> (j - 1) & 1);
        for (int c = 0; c < 3; ++c)
        {
            int t = 0;
            for (int j = 1; j <= m; ++j)
            {
                e[j] = max(d[j], e[j - 1]);
                if (b[j] == 'A' + c)
                    e[j] = max(e[j], d[j - 1] + 1);
                t |= (e[j] - e[j - 1]) << (j - 1);
            }
            to[s][c] = t;
        }
    }
    int u = 0;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fill(f[u ^ 1], f[u ^ 1] + (1 << m), 0);
        for (int s = 0; s < (1 << m); ++s)
        {
            if (!f[u][s])
                continue;
            for (int c = 0; c < 3; ++c)
            {
                if (a[i] != '?' && a[i] != 'A' + c)
                    continue;
                int t = to[s][c];
                f[u ^ 1][t] = (f[u ^ 1][t] + f[u][s]) % mod;
            }
        }
        u ^= 1;
    }
    int ans = 0;
    for (int s = 0; s < (1 << m); ++s)
    {
        if (__builtin_popcount(s) == k)
            ans = (ans + f[u][s]) % mod;
    }
    cout << ans;
}
