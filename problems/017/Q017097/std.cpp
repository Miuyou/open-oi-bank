#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[200010], l[9], r[9];
long long f[9][9], g[9][9];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int x = 1; x <= 8; ++x)
            g[x][a[i]] += r[x];
        ++r[a[i]];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int z = a[i];
        --r[z];
        for (int y = 1; y <= 8; ++y)
            g[z][y] -= r[y];
        for (int x = 1; x <= 8; ++x)
            for (int y = 1; y <= 8; ++y)
                if (x != y && x != z && y != z)
                    ans = (ans + f[x][y] % mod * (g[y][x] % mod)) % mod;
        for (int x = 1; x <= 8; ++x)
            f[x][z] += l[x];
        ++l[z];
    }
    cout << ans;
}
