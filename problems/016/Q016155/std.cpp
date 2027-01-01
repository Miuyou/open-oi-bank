#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int mu[N];
ll price[N], c[N], tmp[N], s[N], w[N], ans[N];
vector<pair<int, int>> ask[N];
int main()
{
    int n, q, m = 1;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int a, v;
        cin >> a >> v;
        price[a] += v;
        m = max(m, a);
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, k;
        cin >> x >> k;
        ask[k].push_back({x, i});
        m = max(m, x);
    }
    mu[1] = 1;
    for (int d = 1; d <= m; ++d)
    {
        for (int j = d + d; j <= m; j += d)
            mu[j] -= mu[d];
        for (int j = d; j <= m; j += d)
            c[d] += price[j];
    }
    for (int g = 1; g <= m; ++g)
    {
        for (int d = 1; d <= m / g; ++d)
        {
            if (!mu[d])
                continue;
            int step = g * d;
            ll add = mu[d] * c[step];
            for (int x = step; x <= m; x += step)
                tmp[x] += add;
        }
        for (int x = g; x <= m; x += g)
        {
            s[x] += tmp[x];
            w[x] += g * tmp[x];
            tmp[x] = 0;
        }
        for (auto [x, id] : ask[g])
            ans[id] = g * s[x] - w[x];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
