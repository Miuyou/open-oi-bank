#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, k, m, c[N], p[N], cnt;
bool vis[N];
long long f[N], pw[N];
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++c[x];
        m = max(m, x);
    }
    f[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!vis[i])
        {
            p[++cnt] = i;
            pw[i] = power(i, k);
            f[i] = pw[i] - 1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int x = p[j] * i;
            vis[x] = 1;
            if (i % p[j] == 0)
            {
                f[x] = f[i] * pw[p[j]] % mod;
                break;
            }
            f[x] = f[i] * f[p[j]] % mod;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        long long t = 0;
        for (int j = i; j <= m; j += i)
            t += c[j];
        ans = (ans + t * (t - 1) / 2 % mod * f[i]) % mod;
    }
    cout << (ans + mod) % mod;
}
