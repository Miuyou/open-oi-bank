#include <bits/stdc++.h>
using namespace std;
const long long lim = 1000000000000000000LL;
long long f[2010][2010];
int a[2010];
int main()
{
    int m, k;
    long long p;
    cin >> m >> k >> p;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    f[m + 1][0] = 1;
    for (int i = m; i; --i)
    {
        __int128 s = 0;
        for (int j = 0; j <= k; ++j)
        {
            s += f[i + 1][j];
            if (j > a[i])
                s -= f[i + 1][j - a[i] - 1];
            f[i][j] = s > lim ? lim : (long long)s;
        }
    }
    if (f[1][k] < p)
    {
        cout << "-1\n";
        return 0;
    }
    for (int i = 1; i <= m && k; ++i)
        for (int j = min(k, a[i]); j >= 0; --j)
        {
            long long t = f[i + 1][k - j];
            if (p > t)
            {
                p -= t;
                continue;
            }
            for (int b = 0; b < j; ++b)
                cout << i << (--k ? ' ' : '\n');
            break;
        }
}
