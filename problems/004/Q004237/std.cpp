#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
long long a[305][305];
long long det(int n)
{
    long long ans = 1;
    for (int j = 1; j <= n; ++j)
    {
        int p = j;
        while (p <= n && !a[p][j])
            ++p;
        if (p > n)
            return 0;
        if (p != j)
        {
            swap(a[p], a[j]);
            ans = (mod - ans) % mod;
        }
        ans = ans * a[j][j] % mod;
        long long inv = power(a[j][j], mod - 2);
        for (int i = j + 1; i <= n; ++i)
        {
            long long k = a[i][j] * inv % mod;
            for (int h = j; h <= n; ++h)
                a[i][h] = (a[i][h] - k * a[j][h] % mod + mod) % mod;
        }
    }
    return ans;
}
int s[205], t[205];
long long fac[1000005], inv[1000005];
int main()
{
    int w, h, k;
    cin >> w >> h >> k;
    for (int i = 1; i <= k; ++i)
        cin >> s[i];
    for (int i = 1; i <= k; ++i)
        cin >> t[i];
    fac[0] = 1;
    for (int i = 1; i <= w + h; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[w + h] = power(fac[w + h], mod - 2);
    for (int i = w + h; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
    for (int i = 1; i <= k; ++i)
        for (int j = 1; j <= k; ++j)
        {
            int d = t[j] - s[i];
            if (d >= 0)
                a[i][j] = fac[w + d] * inv[w] % mod * inv[d] % mod;
        }
    cout << det(k);
}
