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
const int N = 200010;
int a[N], b[N], c[N], x[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i] >> x[i];
    for (int i = n; i >= 1; --i)
    {
        long long s = a[i] * (1 + f[i + 1]) + b[i] * (1 + f[i + 2]) + 1LL * c[i] * x[i];
        f[i] = s % mod * power(a[i] + b[i], mod - 2) % mod;
    }
    cout << f[1];
}
