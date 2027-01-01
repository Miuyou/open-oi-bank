#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long x, int k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
    }
    int t = (n - 1) * (n - 2) / 2 - m;
    k -= m;
    if (k < 0 || k > t)
    {
        puts("0");
        return 0;
    }
    k = min(k, t - k);
    long long a = 1, b = 1;
    for (int i = 1; i <= k; ++i)
    {
        a = a * (t - i + 1) % mod;
        b = b * i % mod;
    }
    cout << a * power(b, mod - 2) % mod;
}
