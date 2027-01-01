#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 998244353;
int n, m, r[N], s[N], a[N], b[N], st[N];
long long p[N];

void work(int endpos[], int dis[])
{
    int t = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (endpos[i])
            st[++t] = i;
        while (t && endpos[st[t]] < i)
            --t;
        dis[i] = t ? i - st[t] : -1;
    }
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        if (u <= v)
            r[u] = max(r[u], v);
        else
            s[n + 1 - u] = max(s[n + 1 - u], n + 1 - v);
    }
    work(r, a);
    work(s, b);
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = 2 * p[i - 1] % mod;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i], y = b[n + 1 - i];
        ans += p[n];
        if (x >= 0)
            ans -= p[n - x];
        if (y >= 0)
            ans -= p[n - y];
        if (x >= 0 && y >= 0)
            ans += p[n - x - y];
    }
    cout << (ans % mod + mod) % mod;
}
