#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int c[N], p[N], cnt;
long long f[N];
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (!c[x]++)
            p[++cnt] = x;
    }
    f[0] = 1;
    for (int i = 1; i <= cnt; ++i)
        f[i] = f[i - 1] * (c[p[i]] + 1) % (mod - 1);
    long long ans = 1, g = 1;
    for (int i = cnt; i; --i)
    {
        long long k = c[p[i]], e = k * (k + 1) / 2 % (mod - 1);
        e = e * f[i - 1] % (mod - 1) * g % (mod - 1);
        ans = ans * power(p[i], e) % mod;
        g = g * (k + 1) % (mod - 1);
    }
    cout << ans;
}
