#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long c[85][85], f[85], g[85];
int main()
{
    int n, p;
    long long m, s = 0;
    cin >> n >> m >> p;
    while (n--)
    {
        long long x;
        cin >> x;
        s ^= x;
    }
    c[0][0] = 1;
    for (int i = 1; i <= p; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    f[0] = 1;
    for (int i = 0; i < 60; ++i)
    {
        fill(g, g + p + 1, 0);
        for (int x = 0; x <= p; ++x)
            if (f[x])
            {
                for (int j = s >> i & 1; j <= p; j += 2)
                {
                    if ((x + j) % 2 != (m >> i & 1))
                        continue;
                    int y = (x + j) / 2;
                    g[y] = (g[y] + f[x] * c[p][j]) % mod;
                }
            }
        copy(g, g + p + 1, f);
    }
    cout << f[0];
}
