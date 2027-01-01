#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
vector<int> e[N];
int a[N], id[N], par[N], ok[N], p[N];
bool dupval[N], vis[N], used[N];
int main()
{
    int n, m, h;
    cin >> n >> m >> h;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        p[i] = 2 * p[i - 1] % mod;
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[j];
            id[j] = j;
            used[j] = false;
        }
        ok[i] = is_sorted(a + 1, a + m + 1) + is_sorted(a + 1, a + m + 1, greater<int>());
        sort(id + 1, id + m + 1, [](int x, int y)
             { return a[x] < a[y]; });
        int c = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (j > 1 && a[id[j]] == a[id[j - 1]])
                dupval[i] = true;
            if (used[j])
                continue;
            ++c;
            for (int x = j; !used[x]; x = id[x])
                used[x] = true;
        }
        par[i] = (m - c) % 2;
    }
    while (h--)
    {
        int x, y;
        cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        if (e[i].empty())
        {
            ans = ans * ok[i] % mod;
            continue;
        }
        vector<int> v = {i};
        vis[i] = true;
        int t = 0;
        bool flex = false;
        for (int j = 0; j < (int)v.size(); ++j)
        {
            int x = v[j];
            t ^= par[x];
            flex |= dupval[x];
            for (int y : e[x])
            {
                if (vis[y])
                    continue;
                vis[y] = true;
                v.push_back(y);
            }
        }
        int b = v.size();
        if (flex)
            ans = ans * p[b] % mod;
        else if (1LL * m * (m - 1) / 2 % 2)
            ans = ans * p[b - 1] % mod;
        else if (t)
            ans = 0;
        else
            ans = ans * p[b] % mod;
    }
    cout << ans;
}
