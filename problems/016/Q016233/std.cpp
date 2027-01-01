#include <bits/stdc++.h>
using namespace std;
const int N = 4010, mod = 998244353;
const long long inf = 1LL << 60;
int p[N], w[N], g[N];
long long f[N];
bool vis[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    fill(f + 1, f + k + 1, inf);
    g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int s = 0;
        long long v = 0;
        for (int x = i; !vis[x]; x = p[x])
        {
            vis[x] = 1;
            ++s;
            v += w[x];
        }
        for (int j = k; j >= s; --j)
        {
            if (f[j - s] == inf)
                continue;
            long long d = f[j - s] + v;
            if (d < f[j])
            {
                f[j] = d;
                g[j] = g[j - s];
            }
            else if (d == f[j])
                g[j] = (g[j] + g[j - s]) % mod;
        }
    }
    if (f[k] == inf)
        cout << "-1 0";
    else
        cout << f[k] << " " << g[k];
}
