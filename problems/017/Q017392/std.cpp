#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;

long long inv(long long x)
{
    long long r = 1;
    for (int i = mod - 2; i; i >>= 1)
    {
        if (i & 1)
            r = r * x % mod;
        x = x * x % mod;
    }
    return r;
}

const int N = 200005;
long long a[N], b[N], c[N], x[N], y[N], z[N], f[N];
int main()
{
    int n;
    cin >> n >> f[n + 1];
    for (int i = 0; i < n; ++i)
        cin >> a[i] >> b[i] >> c[i] >> x[i] >> y[i] >> z[i];
    for (int i = n - 1; i >= 0; --i)
    {
        long long s = a[i] * x[i] % mod;
        s += b[i] * (y[i] + f[i + 1]) % mod;
        s += c[i] * (z[i] + f[i + 2]) % mod;
        f[i] = s * inv(b[i] + c[i]) % mod;
    }
    cout << f[0];
}
