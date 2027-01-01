#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int f[2][N][2][3];
int main()
{
    int n, l, r;
    cin >> n;
    f[0][0][0][0] = 1;
    for (int i = 0; i < n - 1; ++i)
    {
        cin >> l >> r;
        int u = i % 2;
        memset(f[1 - u], 0, sizeof f[1 - u]);
        for (int j = 0; j <= i; ++j)
            for (int d = 0; d < 2; ++d)
                for (int t = 0; t <= 2; ++t)
                {
                    int w = f[u][j][d][t];
                    if (!w)
                        continue;
                    for (int e = 0; e < 2; ++e)
                    {
                        int p = e ? n - (i - j) : j + 1;
                        int c = d == e ? t + 1 : 1;
                        if (p < l || p > r || c > 2)
                            continue;
                        int &v = f[1 - u][j + (e == 0)][e][c];
                        v = (v + w) % mod;
                    }
                }
    }
    cin >> l >> r;
    int ans = 0;
    for (int j = l - 1; j < r; ++j)
        for (int d = 0; d < 2; ++d)
            for (int t = 0; t <= 2; ++t)
                ans = (ans + f[(n - 1) % 2][j][d][t]) % mod;
    cout << ans;
}
