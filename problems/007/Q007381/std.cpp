#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 998244353;
int f[N], g[N];
long long qpow(long long a, int b)
{
    long long ans = 1;
    while (b)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ans;
}
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    f[0] = 1;
    long long fac = 1;
    for (int i = 1; i <= n; ++i)
    {
        fac = fac * i % mod;
        int sum = 0;
        for (int j = 0; j <= r; ++j)
        {
            sum = (sum + f[j]) % mod;
            if (j >= i)
                sum = (sum - f[j - i] + mod) % mod;
            g[j] = sum;
        }
        copy(g, g + r + 1, f);
    }
    int ans = 0;
    for (int i = l; i <= r; ++i)
        ans = (ans + f[i]) % mod;
    cout << ans * qpow(fac, mod - 2) % mod << '\n';
}
