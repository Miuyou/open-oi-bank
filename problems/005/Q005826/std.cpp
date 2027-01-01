#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int main()
{
    int n;
    cin >> n;
    long long s = 0, t = 0, ans = 0;
    for (long long j = 1; j <= n; ++j)
    {
        long long x, p = 10;
        cin >> x;
        while (p <= x)
            p *= 10;
        long long a = (s * j - t) % mod, b = j * (j - 1) / 2 % mod;
        ans = (ans + a * (p % mod) + b * x) % mod;
        s = (s + x) % mod;
        t = (t + j * x) % mod;
    }
    cout << (ans + mod) % mod;
}
