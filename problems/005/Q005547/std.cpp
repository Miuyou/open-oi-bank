#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int n, p[N], d[N], q[N], r;
void build()
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    for (int i = 1; i <= r; ++i)
    {
        int x = p[q[i]];
        if (!--d[x])
            q[++r] = x;
    }
}

const int mod = 998244353;
int f[N][N];
int main()
{
    int k;
    cin >> n >> k;
    build();
    for (int i = 1; i <= n; ++i)
        fill(f[i] + 1, f[i] + k + 1, 1);
    for (int i = 1; i <= r; ++i)
    {
        int x = q[i], y = p[x], t = 0;
        for (int j = 1; j <= k; ++j)
        {
            t = (t + f[x][j]) % mod;
            f[y][j] = 1LL * f[y][j] * t % mod;
        }
    }
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            vector<int> v;
            for (int x = i; d[x]; x = p[x])
            {
                d[x] = 0;
                v.push_back(x);
            }
            int total = 0;
            for (int j = 1; j <= k; ++j)
            {
                long long t = 1;
                for (int x : v)
                    t = t * f[x][j] % mod;
                total = (total + t) % mod;
            }
            ans = ans * total % mod;
        }
    cout << ans;
}
