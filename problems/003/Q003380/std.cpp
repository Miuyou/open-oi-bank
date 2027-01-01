#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
int a[16][16];
long long w[N], f[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> a[i][j];
    w[0] = -c;
    for (int s = 1; s < (1 << n); ++s)
    {
        int b = s & -s, i = __builtin_ctz(b);
        w[s] = w[s ^ b];
        for (int j = 0; j < n; ++j)
            if ((s ^ b) >> j & 1)
                w[s] += a[i][j];
        f[s] = -(1LL << 60);
        for (int t = s; t; t = (t - 1) & s)
        {
            if (t & b)
                f[s] = max(f[s], w[t] + f[s ^ t]);
        }
    }
    cout << f[(1 << n) - 1];
}
