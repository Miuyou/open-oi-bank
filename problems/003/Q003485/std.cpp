#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long s[200005], inv[105];
long long power(long long a, int k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= 100; ++i)
        inv[i] = power(i, mod - 2);
    for (int i = 1; i <= n; ++i)
    {
        int c, p, b;
        scanf("%d%d%d", &c, &p, &b);
        long long d = (s[i - 1] - s[b - 1] + mod) % mod;
        long long x = (100LL * c + (100 - p) * d) % mod * inv[p] % mod;
        s[i] = (s[i - 1] + x) % mod;
    }
    cout << s[n];
}
