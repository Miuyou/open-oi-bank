#include <bits/stdc++.h>
using namespace std;
const long long lim = 1000000000000000000LL;
long long f[2010][2010];
bool used[2010];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    f[0][0] = 1;
    for (int r = 1; r <= n; ++r)
    {
        f[r][0] = min<__int128>(lim, (__int128)r * f[r - 1][0]);
        for (int c = 1; c <= r; ++c)
        {
            __int128 t = (__int128)(r - c) * f[r - 1][c - 1];
            if (c >= 2)
                t += (__int128)(c - 1) * f[r - 1][c - 2];
            f[r][c] = t > lim ? lim : (long long)t;
        }
    }
    if (k > f[n][n])
    {
        cout << "-1\n";
        return 0;
    }
    int c = n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            if (used[j] || i == j)
                continue;
            int x = c - !used[i] - (j > i);
            long long t = f[n - i][x];
            if (k > t)
            {
                k -= t;
                continue;
            }
            cout << j << (i == n ? '\n' : ' ');
            used[j] = true;
            c = x;
            break;
        }
}
