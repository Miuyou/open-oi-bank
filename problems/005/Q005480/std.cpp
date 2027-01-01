#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

const int mod = 998244353;
long long power(long long x, int e)
{
    long long ans = 1;
    for (; e; e >>= 1)
    {
        if (e & 1)
            ans = ans * x % mod;
        x = x * x % mod;
    }
    return ans;
}

int a[N], h[N];
long long f[N], g[N], ans = 1;
void dfs(int x, int p)
{
    long long z = 0;
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            z += h[y];
        }
    long long t = a[x] + h[x] - z;
    if (t < 0 || t > 2 * a[x] || t % 2)
    {
        ans = 0;
        return;
    }
    t /= 2;
    ans = ans * f[a[x]] % mod * g[t] % mod * g[a[x] - t] % mod;
}

int main()
{
    cin >> n;
    int s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
    }
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    f[0] = 1;
    for (int i = 1; i <= s; ++i)
        f[i] = f[i - 1] * i % mod;
    g[s] = power(f[s], mod - 2);
    for (int i = s; i; --i)
        g[i - 1] = g[i] * i % mod;

    dfs(1, 0);
    cout << ans;
}
