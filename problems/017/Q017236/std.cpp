#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], h[N], c[N], a[N], sz[N];
vector<int> v[N];
map<int, int> f[N];
int main()
{
    int n;
    cin >> n;
    for (int x = 1; x <= n; ++x)
    {
        cin >> p[x];
        if (x > 1)
        {
            v[p[x]].push_back(x);
            h[x] = h[p[x]] + 1;
        }
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    const long long inf = 1LL << 60;
    long long ans = -inf;
    for (int x = n; x >= 1; --x)
    {
        int t = 0;
        sz[x] = 1;
        for (int y : v[x])
        {
            if (sz[y] > sz[t])
                t = y;
            sz[x] += sz[y];
        }
        if (t)
            f[x].swap(f[t]);
        if (f[x].count(c[x]))
            ans = max(ans, 1LL * f[x][c[x]] + a[x] + h[x]);
        f[x][c[x]] = a[x] - h[x];
        for (int y : v[x])
            if (y != t)
            {
                for (auto [k, w] : f[y])
                {
                    auto it = f[x].find(k);
                    if (it == f[x].end())
                        f[x][k] = w;
                    else
                    {
                        ans = max(ans, 1LL * w + it->second + 2 * h[x]);
                        if (k != c[x])
                            it->second = max(it->second, w);
                    }
                }
                f[y].clear();
            }
    }
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
