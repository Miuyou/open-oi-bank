#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
const int mod = 998244353;
int a[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long inv = power(m, mod - 2, mod), p = 1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], y;
        cin >> y;
        if (x && y)
        {
            if (x > y)
                ans = (ans + p) % mod;
            if (x != y)
                p = 0;
        }
        else
        {
            long long d;
            if (!x && !y)
                d = (m - 1LL) * ((mod + 1) / 2) % mod;
            else
                d = x ? x - 1 : m - y;
            ans = (ans + p * d % mod * inv) % mod;
            p = p * inv % mod;
        }
    }
    cout << ans;
}
