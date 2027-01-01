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

vector<edge> v[N];
int a[N], b[N];
long long d[N], t;
long long work(int k)
{
    if (a[1] > k || a[n] > k)
        return inf;
    priority_queue<node> q;
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        auto [x, s] = q.top();
        q.pop();
        if (s != d[x])
            continue;
        if (x == n)
            return s;
        for (auto [y, w] : v[x])
            if (a[y] <= k && d[y] > s + w)
            {
                d[y] = s + w;
                q.push({y, d[y]});
            }
    }
    return inf;
}
int main()
{
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    sort(b + 1, b + n + 1);
    int l = 1, r = n + 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (work(b[mid]) <= t)
            r = mid;
        else
            l = mid + 1;
    }
    if (l == n + 1)
        puts("-1");
    else
        cout << b[l] << " " << work(b[l]);
}
