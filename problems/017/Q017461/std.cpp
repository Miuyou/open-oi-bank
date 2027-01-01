#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 110;
int n, a[N];
long long f[N][N], p[N], q[N], ans[N];
long long calc(int x)
{
    for (int i = 1; i < n; ++i)
        f[i][i + 1] = 1;
    for (int len = 3; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 0;
            for (int i = l + 1; i < r; ++i)
            {
                long long z = f[l][i] * f[i][r] % mod;
                if (a[l] != a[i] && a[i] != a[r] && a[r] != a[l])
                    z = z * x % mod;
                f[l][r] = (f[l][r] + z) % mod;
            }
        }
    }
    return f[1][n];
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int d = n - 2;
    p[0] = 1;
    for (int i = 0; i <= d; ++i)
    {
        for (int j = i + 1; j >= 1; --j)
            p[j] = (p[j - 1] - i * p[j] % mod + mod) % mod;
        p[0] = 0;
    }
    for (int i = 0; i <= d; ++i)
    {
        q[d] = p[d + 1];
        for (int j = d; j >= 1; --j)
            q[j - 1] = (p[j] + i * q[j]) % mod;
        long long z = 1;
        for (int j = 0; j <= d; ++j)
            if (i != j)
                z = z * (i - j + mod) % mod;
        long long t = calc(i) * power(z, mod - 2) % mod;
        for (int j = 0; j <= d; ++j)
            ans[j] = (ans[j] + t * q[j]) % mod;
    }
    for (int i = 0; i <= d; ++i)
        cout << ans[i] << " ";
}
