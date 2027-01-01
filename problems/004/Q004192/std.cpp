#include <bits/stdc++.h>
using namespace std;
const long long lim = 1000000000000000000LL;
long long f[2010][2010];
int main()
{
    int n, k;
    long long t;
    cin >> n >> k >> t;
    f[0][k] = 1;
    for (int r = 1; r <= n; ++r)
        for (int g = 0; g <= k; ++g)
        {
            __int128 v = (__int128)g * f[r - 1][g] + f[r - 1][g + 1];
            f[r][g] = v > lim ? lim : (long long)v;
        }
    if (t > f[n][0])
    {
        cout << "-1\n";
        return 0;
    }
    int g = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= min(k, g + 1); ++j)
        {
            int h = max(j, g);
            if (t > f[n - i][h])
                t -= f[n - i][h];
            else
            {
                cout << j << (i == n ? '\n' : ' ');
                g = h;
                break;
            }
        }
}
