#include <bits/stdc++.h>
using namespace std;
int a[310];
long long f[50010], g[50010];
int main()
{
    int m, n = 0, b = 1;
    long long mod;
    cin >> m >> mod;
    mod *= 2;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i];
        n += a[i];
        if (a[i] % 2)
            b = 0;
    }
    if (n % 2)
    {
        cout << "0\n";
        return 0;
    }
    n /= 2;
    f[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        long long s = 0;
        for (int j = 0; j <= n; ++j)
        {
            s += f[j];
            if (j > a[i])
                s -= f[j - a[i] - 1];
            s = (s + mod) % mod;
            g[j] = s;
        }
        copy(g, g + n + 1, f);
    }
    cout << (f[n] + b) % mod / 2 << "\n";
}
