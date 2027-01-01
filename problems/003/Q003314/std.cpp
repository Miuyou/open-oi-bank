#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int M = 400010;
const int mod = 1000000007;
vector<int> v[N];
int a[M], b[M], f[N], g[N], d[N], que[N];
int main()
{
    int n, m, s, t, l = 0, r = 0;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &a[i], &b[i]);
        v[a[i]].push_back(b[i]);
        d[b[i]]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    f[s] = g[t] = 1;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
        {
            f[y] = (f[y] + f[x]) % mod;
            if (!--d[y])
                que[r++] = y;
        }
    }
    for (int i = n - 1; i >= 0; --i)
    {
        int x = que[i];
        for (auto y : v[x])
            g[x] = (g[x] + g[y]) % mod;
    }
    for (int i = 1; i <= m; ++i)
        printf("%lld%c", 1LL * f[a[i]] * g[b[i]] % mod, i < m ? ' ' : '\n');
}
