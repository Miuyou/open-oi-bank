#include <bits/stdc++.h>
using namespace std;
const int N = 50;
const int mod = 1000000007;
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
int x[N], y[N], p[N], sz[N];
long long pw[N];
int root(int u)
{
    return p[u] == u ? u : p[u] = root(p[u]);
}
int main()
{
    int n, m;
    cin >> n >> m;
    map<int, int> id;
    int k = 0;
    for (int i = 0; i < m; ++i)
    {
        int a, b;
        cin >> a >> b;
        if (!id.count(a))
            id[a] = ++k;
        if (!id.count(b))
            id[b] = ++k;
        x[i] = id[a];
        y[i] = id[b];
    }
    for (int i = 0; i <= m && i + 2 <= n; ++i)
        pw[i] = power(n, n - i - 2);
    long long ans = 0;
    for (int mask = 0; mask < (1 << m); ++mask)
    {
        for (int i = 1; i <= k; ++i)
        {
            p[i] = i;
            sz[i] = 1;
        }
        bool ok = true;
        for (int i = 0; i < m; ++i)
        {
            if (!(mask >> i & 1))
                continue;
            int a = root(x[i]), b = root(y[i]);
            if (a == b)
            {
                ok = false;
                break;
            }
            p[a] = b;
            sz[b] += sz[a];
        }
        if (!ok)
            continue;
        int j = __builtin_popcount(mask);
        long long z = 1;
        if (j < n - 1)
        {
            z = pw[j];
            for (int i = 1; i <= k; ++i)
            {
                if (p[i] == i)
                    z = z * sz[i] % mod;
            }
        }
        if (j % 2)
            ans -= z;
        else
            ans += z;
    }
    cout << (ans % mod + mod) % mod;
}
