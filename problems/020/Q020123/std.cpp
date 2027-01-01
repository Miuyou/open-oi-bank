#include <bits/stdc++.h>
using namespace std;
const int N = 200005, mod = 998244353;
int pre[N], nxt[N];
long long power(long long a, int b)
{
    long long r = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            r = r * a % mod;
    return r;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        if (nxt[u] || pre[v])
        {
            cout << 0 << "\n";
            return 0;
        }
        nxt[u] = v;
        pre[v] = u;
    }
    int s = 0, seen = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (pre[i] || nxt[i])
            ++s;
        if (!pre[i])
            for (int j = i; j; j = nxt[j])
                ++seen;
    }
    if (seen < n || s > k)
    {
        cout << 0 << "\n";
        return 0;
    }
    vector<long long> f(n + 1, 1);
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % mod;
    long long den = f[k - s] * f[n - k] % mod;
    cout << f[n - s] * power(den, mod - 2) % mod * f[k - m] % mod << "\n";
}
