#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N], w[N];
vector<int> a[N], b[N];
long long f[N], g[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        cin >> l[i] >> r[i] >> w[i];
        a[r[i]].push_back(i);
        b[l[i]].push_back(i);
    }
    for (int t = 1; t <= n; ++t)
    {
        f[t] = f[t - 1];
        for (int i : a[t])
            f[t] = max(f[t], f[l[i] - 1] + w[i]);
    }
    for (int t = n; t >= 1; --t)
    {
        g[t] = g[t + 1];
        for (int i : b[t])
            g[t] = max(g[t], g[r[i] + 1] + w[i]);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cout << f[x - 1] + g[y + 1] << '\n';
    }
}
