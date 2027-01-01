#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long f[1005], g[1005];
int main()
{
    int n, k;
    long long m;
    cin >> n >> m >> k;
    if (n == 1)
    {
        cout << (k ? 0 : m);
        return 0;
    }
    if (m == 1 && n >= 3)
    {
        cout << 0;
        return 0;
    }
    f[0] = m * (m - 1) % mod;
    g[1] = m;
    for (int i = 3; i <= n; ++i)
    {
        for (int j = k; j >= 0; --j)
        {
            f[j] = (f[j] * (m - 2) + g[j] * (m - 1)) % mod;
            g[j] = j ? f[j - 1] : 0;
        }
    }
    cout << (f[k] + g[k]) % mod;
}
