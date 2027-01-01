#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
char s[N], t[N];
int f[N][2], g[N][2];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1) >> (t + 1);
    f[0][0] = 1;
    for (int i = n; i >= 1; --i)
    {
        int c[2][2] = {};
        for (int u = 0; u < 2; ++u)
            for (int x = 0; x <= 9; ++x)
                for (int y = 0; y <= 9; ++y)
                {
                    if (t[i] == '1' && x == y)
                        continue;
                    int a = x + y + u;
                    if (a % 10 == s[i] - '0')
                        ++c[u][a / 10];
                }
        for (int j = 0; j <= k; ++j)
            g[j][0] = g[j][1] = 0;
        for (int j = 0; j <= k; ++j)
            for (int u = 0; u < 2; ++u)
                for (int v = 0; v <= 1 && j + v <= k; ++v)
                    g[j + v][v] = (g[j + v][v] + 1LL * f[j][u] * c[u][v]) % mod;
        for (int j = 0; j <= k; ++j)
            for (int u = 0; u < 2; ++u)
                f[j][u] = g[j][u];
    }
    cout << f[k][0];
}
