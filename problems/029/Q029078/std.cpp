#include <bits/stdc++.h>
using namespace std;

const int N = 200010;
int n, m, d[N], c[N];
vector<int> g[N];
bool vis[N];

int decompose()
{
    set<pair<int, int>> q;
    for (int x = 1; x <= n; ++x)
        q.insert({d[x], x});
    int k = 0;
    while (!q.empty())
    {
        auto [w, x] = *q.begin();
        q.erase(q.begin());
        k = max(k, w);
        c[x] = k;
        vis[x] = true;
        for (int y : g[x])
            if (!vis[y])
            {
                q.erase({d[y], y});
                --d[y];
                q.insert({d[y], y});
            }
    }
    return k;
}

void print_order(int k)
{
    set<int> q;
    for (int x = 1; x <= n; ++x)
    {
        vis[x] = false;
        d[x] = int(g[x].size());
        if (d[x] <= k)
            q.insert(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = *q.begin();
        q.erase(q.begin());
        cout << x << (i == n ? '\n' : ' ');
        vis[x] = true;
        for (int y : g[x])
            if (!vis[y])
            {
                --d[y];
                if (d[y] == k)
                    q.insert(y);
            }
    }
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
        ++d[x];
        ++d[y];
    }
    int k = decompose();
    cout << k << '\n';
    for (int x = 1; x <= n; ++x)
        cout << c[x] << (x == n ? '\n' : ' ');
    print_order(k);
    return 0;
}
