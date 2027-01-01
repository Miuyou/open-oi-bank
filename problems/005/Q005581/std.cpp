#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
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
long long d[N];
priority_queue<node> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int w, k;
        cin >> w >> k;
        while (k--)
        {
            int x;
            cin >> x;
            v[x].push_back({n + i, w});
            v[n + i].push_back({x, 0});
        }
    }
    fill(d + 1, d + n + m + 1, inf);
    d[1] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (t != d[x])
            continue;
        for (auto [y, w] : v[x])
            if (d[y] > t + w)
            {
                d[y] = t + w;
                q.push({y, d[y]});
            }
    }
    cout << (d[n] == inf ? -1 : d[n]);
}
