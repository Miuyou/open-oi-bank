#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], p[N], s[N][2], d[70], sgn[70];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 2; i <= m; ++i)
        if (!p[i])
        {
            for (int j = i; j <= m; j += i)
                if (!p[j])
                    p[j] = i;
        }
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], k = 1;
        d[0] = sgn[0] = 1;
        while (x > 1)
        {
            int y = p[x];
            while (x % y == 0)
                x /= y;
            for (int j = 0; j < k; ++j)
            {
                d[j + k] = d[j] * y;
                sgn[j + k] = -sgn[j];
            }
            k *= 2;
        }
        long long f[2] = {0, 1};
        for (int j = 0; j < k; ++j)
        {
            f[0] += sgn[j] * s[d[j]][1];
            f[1] += sgn[j] * s[d[j]][0];
        }
        for (int t = 0; t < 2; ++t)
        {
            f[t] = (f[t] % mod + mod) % mod;
            for (int j = 0; j < k; ++j)
                s[d[j]][t] = (s[d[j]][t] + f[t]) % mod;
        }
    }
    cout << s[1][0];
}
