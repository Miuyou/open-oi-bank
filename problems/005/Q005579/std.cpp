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

vector<edge> v[N], u[N];
long long a[N], b[N];
priority_queue<node> q;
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
    fill(a + 1, a + n + 1, inf);
    fill(b + 1, b + n + 1, inf);
    a[n] = 0;
    q.push({n, 0});
    while (!q.empty())
    {
        auto [x, d] = q.top();
        q.pop();
        if (d != a[x] && d != b[x])
            continue;
        for (auto [y, w] : u[x])
        {
            long long t = d + w;
            if (t < a[y])
            {
                b[y] = a[y];
                a[y] = t;
                q.push({y, t});
            }
            if (t > a[y] && t < b[y])
            {
                b[y] = t;
                q.push({y, t});
            }
        }
    }
    if (b[1] == inf)
    {
        puts("-1");
        return 0;
    }
    long long t = b[1];
    int x = 1;
    cout << t << "\n1";
    while (t)
    {
        int p = n + 1, c = 0;
        for (auto [y, w] : v[x])
            if (y < p && (a[y] + w == t || b[y] + w == t))
            {
                p = y;
                c = w;
            }
        x = p;
        t -= c;
        cout << " " << x;
    }
}
