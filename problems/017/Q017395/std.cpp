#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;

long long inv(long long x)
{
    long long r = 1;
    for (int i = mod - 2; i; i >>= 1)
    {
        if (i & 1)
            r = r * x % mod;
        x = x * x % mod;
    }
    return r;
}

using Int = __int128;
const int N = 30;
int d[N], k[N], c[N], h[N];
bool vis[N];
Int sum[N];
vector<int> rev[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> h[i];
    for (int i = 1, u, v; i <= m; ++i)
    {
        cin >> u >> v;
        rev[v].push_back(u);
        ++d[u];
    }
    Int D = 1;
    for (int i = 1; i <= n; ++i)
        sum[i] = 1LL * d[i] * d[i] * c[i];
    while (true)
    {
        int u = 0, b = 1;
        Int a;
        for (int i = 1; i <= n; ++i)
            if (!vis[i])
            {
                int t = k[i] * (2 * d[i] - k[i]);
                Int s = D * h[i];
                if (t && sum[i] < s * t)
                    s = sum[i];
                else
                    t = 1;
                if (!u || s * b < a * t)
                    u = i, a = s, b = t;
            }
        D *= b;
        if (u == 1)
        {
            long long x = a % mod;
            long long y = D % mod;
            cout << x * inv(y) % mod;
            return 0;
        }
        vis[u] = true;
        for (int i = 1; i <= n; ++i)
            if (!vis[i])
                sum[i] *= b;
        for (int v : rev[u])
            if (!vis[v])
            {
                ++k[v];
                sum[v] += a * (2 * (d[v] - k[v]) + 1);
            }
    }
}
