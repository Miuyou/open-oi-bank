#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[1005], g[1005];
int main()
{
    int n, h, x;
    cin >> n >> h >> x;
    f[x] = 1;
    for (int i = 1; i < n; ++i)
    {
        for (int j = 1; j <= h; ++j)
            g[j] = (1LL * f[j - 1] + f[j] + f[j + 1]) % mod;
        for (int j = 1; j <= h; ++j)
            f[j] = g[j];
    }
    cout << f[1] << " " << f[h];
}
