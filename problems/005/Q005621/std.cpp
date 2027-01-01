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

long long a[N];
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
    long long l;
    cin >> n >> m >> l;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    work(v, 1, a);
    int cnt = 0, mid = 0;
    for (int x = 1; x <= n; ++x)
    {
        if (a[x] == l)
            cnt++;
        for (auto [y, w] : v[x])
        {
            long long r = l - a[x];
            if (r <= 0 || r >= w)
                continue;
            long long t = a[y] + w - r;
            if (t > l || (t == l && x < y))
                mid++;
        }
    }
    cout << cnt << " " << mid;
}
