#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 62;
struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;

long long a[N], b[N];
vector<edge> v[N], u[N];
void work(vector<edge> g[], int s, long long d[])
{
    priority_queue<node> q;
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;
        for (auto [y, w] : g[x])
            if (t + w < d[y])
            {
                d[y] = t + w;
                q.push({y, d[y]});
            }
    }
}

vector<int> g[N];
int deg[N], f[N];
queue<int> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        u[y].push_back({x, w});
    }
    work(v, 1, a);
    work(u, n, b);
    if (a[n] == inf)
    {
        puts("NONE");
        return 0;
    }
    int cnt = 0;
    for (int x = 1; x <= n; ++x)
        if (a[x] != inf)
        {
            for (auto [y, w] : v[x])
                if (b[y] != inf && a[x] + w + b[y] == a[n])
                {
                    g[x].push_back(y);
                    deg[y]++;
                }
        }
    for (int i = 1; i <= n; ++i)
        if (!deg[i])
            q.push(i);
    f[1] = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        cnt++;
        for (int y : g[x])
        {
            f[y] = (f[y] + f[x]) % 998244353;
            if (!--deg[y])
                q.push(y);
        }
    }
    if (cnt < n)
        puts("INFINITE");
    else
        cout << f[n];
}
