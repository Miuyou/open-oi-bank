#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
const long long inf = 1LL << 62;
struct edge
{
    int y;
    long long w;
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

long long a[N], h[N];
vector<edge> v[N];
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

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
    }
    for (int i = 1; i <= n; ++i)
        for (int x = 1; x <= n; ++x)
            for (auto [y, w] : v[x])
                if (h[y] > h[x] + w)
                {
                    if (i == n)
                    {
                        puts("INVALID");
                        return 0;
                    }
                    h[y] = h[x] + w;
                }
    for (int x = 1; x <= n; ++x)
        for (auto &e : v[x])
            e.w += h[x] - h[e.y];
    for (int x = 1; x <= n; ++x)
    {
        work(v, x, a);
        int cnt = 0;
        long long sum = 0;
        for (int i = 1; i <= n; ++i)
            if (i != x && a[i] != inf)
            {
                cnt++;
                sum += a[i] + h[i] - h[x];
            }
        cout << cnt << " " << sum << "\n";
    }
}
