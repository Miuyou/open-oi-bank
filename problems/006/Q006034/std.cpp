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
int a[20];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
    {
        string s;
        cin >> s;
        for (char c : s)
            a[i] |= 1 << (c - 'a');
    }
    long long ans = 0;
    for (int i = 1; i < (1 << n); ++i)
    {
        int x = (1 << 26) - 1, c = __builtin_popcount(i);
        for (int j = 0; j < n; ++j)
            if (i >> j & 1)
                x &= a[j];
        long long z = c * power(__builtin_popcount(x), k, mod) % mod;
        ans += (c & 1) ? z : -z;
    }
    cout << (ans % mod + mod) % mod;
}
