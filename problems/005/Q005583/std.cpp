#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 62;
struct edge
{
    int y, a, b, c;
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
long long d[N];
priority_queue<node> q;
int main()
{
    int t;
    cin >> n >> m >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, a, b, c;
        cin >> x >> y >> a >> b >> c;
        v[x].push_back({y, a, b, c});
    }
    fill(d + 1, d + n + 1, inf);
    d[1] = t;
    q.push({1, t});
    while (!q.empty())
    {
        auto [x, s] = q.top();
        q.pop();
        if (d[x] != s)
            continue;
        for (auto [y, a, b, c] : v[x])
        {
            long long z = 1LL * a + c;
            if (s > a)
                z += (s - a + b - 1) / b * b;
            if (z < d[y])
            {
                d[y] = z;
                q.push({y, z});
            }
        }
    }
    cout << (d[n] == inf ? -1 : d[n]);
}
