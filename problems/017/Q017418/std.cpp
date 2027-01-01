#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int f[1 << 18][3], c[9], w[9];
int main()
{
    int n, s, t;
    cin >> n >> s >> t;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        ++c[a % 3 * 3 + b % 3];
    }
    int p = 1;
    for (int j = 0; j < 9; ++j)
    {
        w[j] = p;
        p *= c[j] + 1;
    }
    f[0][s] = 1;
    for (int i = 0; i < p; ++i)
    {
        for (int j = 0; j < 9; ++j)
        {
            int u = i / w[j] % (c[j] + 1);
            if (u == c[j])
                continue;
            for (int x = 0; x < 3; ++x)
            {
                int y = (j / 3 * x + j % 3) % 3;
                int &z = f[i + w[j]][y];
                z = (z + 1LL * f[i][x] * (c[j] - u)) % mod;
            }
        }
    }
    cout << f[p - 1][t];
}
