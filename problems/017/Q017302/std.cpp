#include <bits/stdc++.h>
using namespace std;
const int N = 190, inf = 1000000000;
int c[N], a[N], f[1 << 9][N];
vector<int> v[N];
struct node
{
    int x, d;
    bool operator<(const node &u) const
    {
        return d > u.d;
    }
};
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        string t;
        cin >> c[i] >> t;
        for (int j = 0; j < k; ++j)
            if (t[j] == '1')
                a[i] |= 1 << j;
    }
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int all = (1 << k) - 1;
    for (int s = 1; s <= all; ++s)
    {
        priority_queue<node> q;
        for (int x = 1; x <= n; ++x)
        {
            int d = (a[x] & s) == s ? c[x] : inf;
            for (int t = (s - 1) & s; t; t = (t - 1) & s)
            {
                d = min(d, f[t][x] + f[s ^ t][x] - c[x]);
            }
            f[s][x] = d;
            if (d < inf)
                q.push({x, d});
        }
        while (!q.empty())
        {
            auto t = q.top();
            q.pop();
            int x = t.x;
            if (t.d != f[s][x])
                continue;
            for (int y : v[x])
                if (t.d + c[y] < f[s][y])
                {
                    f[s][y] = t.d + c[y];
                    q.push({y, f[s][y]});
                }
        }
    }
    int ans = *min_element(f[all] + 1, f[all] + n + 1);
    cout << (ans == inf ? -1 : ans);
}
