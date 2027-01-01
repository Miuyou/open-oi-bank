#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
long long pre[200010];
int main()
{
    int n;
    cin >> n;
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        long long v = pre[r];
        if (l)
            v = (v - pre[l - 1] + mod) % mod;
        f = (1LL * i * (i - l - r) % mod + mod + v * power(r - l + 1, mod - 2)) % mod;
        pre[i] = (pre[i - 1] + 1LL * i * i + f) % mod;
    }
    cout << f;
}
