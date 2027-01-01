#include <bits/stdc++.h>
using namespace std;
const int N = 5000000 + 10;
const int mod = 1000000007;
int f[N], prime[N], memo[2200], s;
long long n;
void init()
{
    int k = 1, tot = 0;
    while (1ll * k * k * k < n)
        ++k;
    s = min(n, 1ll * k * k);
    for (int i = 2; i <= s; ++i)
    {
        if (!f[i])
        {
            prime[++tot] = i;
            f[i] = i - 1;
        }
        for (int j = 1; j <= tot && prime[j] <= s / i; ++j)
        {
            int p = prime[j];
            if (i % p == 0)
            {
                f[i * p] = f[i] * p;
                break;
            }
            f[i * p] = f[i] * (p - 1);
        }
    }
    for (int i = 2; i <= s; ++i)
        f[i] = (f[i - 1] + 1ll * i * f[i] / 2) % mod;
    memset(memo, -1, sizeof(memo));
}
long long dfs(long long x)
{
    if (x <= s)
        return f[x];
    int id = n / x;
    if (memo[id] != -1)
        return memo[id];
    long long y = x % mod;
    long long ans = y * (y - 1) % mod * (y + 1) % mod * 166666668 % mod;
    for (long long l = 2, r; l <= x; l = r + 1)
    {
        long long q = x / l;
        r = x / q;
        long long sum = (l + r) % mod * ((r - l + 1) % mod) % mod * 500000004 % mod;
        ans = (ans - sum * dfs(q)) % mod;
    }
    return memo[id] = (ans + mod) % mod;
}
int main()
{
    cin >> n;
    init();
    cout << dfs(n);
}
