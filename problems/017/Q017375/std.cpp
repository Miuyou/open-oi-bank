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
int cnt[200010];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    long long d = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        d += i - 1 - cnt[x];
        ++cnt[x];
    }
    long long c = 1LL * n * (n - 1) / 2 % mod;
    long long p = (c - 1) * power(c, mod - 2) % mod;
    cout << d % mod * power(p, k) % mod;
}
