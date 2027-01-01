#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
struct edge
{
    int y, w;
};
struct node
{
    int x, k;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N];
long long d[N][10];
priority_queue<node> q;
void relax(int x, int k, long long w)
{
    if (d[x][k] <= w)
        return;
    d[x][k] = w;
    q.push({x, k, w});
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
    }
    memset(d, 63, sizeof d);
    relax(1, 0, 0);
    while (!q.empty())
    {
        node a = q.top();
        q.pop();
        if (a.d != d[a.x][a.k])
            continue;
        for (auto e : v[a.x])
        {
            relax(e.y, a.k ? k + 1 : 0, a.d + e.w);
            if (a.k < k)
                relax(e.y, a.k + 1, a.d);
        }
    }
    long long ans = *min_element(d[n], d[n] + k + 2);
    cout << (ans >= (1LL << 60) ? -1 : ans);
}
