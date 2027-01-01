#include <bits/stdc++.h>
using namespace std;
const int N = 100010;

struct edge
{
    int y, w;
};
struct node
{
    int x, k, f;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;

vector<edge> v[N];
long long d[N][9][2];
priority_queue<node> q;
void add(int x, int k, int f, long long s)
{
    if (d[x][k][f] <= s)
        return;
    d[x][k][f] = s;
    q.push({x, k, f, s});
}
int main()
{
    int k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    memset(d, 63, sizeof(d));
    add(1, 0, 0, 0);
    while (!q.empty())
    {
        auto [x, z, f, s] = q.top();
        q.pop();
        if (s != d[x][z][f])
            continue;
        if (x == n)
        {
            cout << s;
            return 0;
        }
        for (auto [y, w] : v[x])
        {
            add(y, z, 0, s + w);
            if (!f && z < k)
                add(y, z + 1, 1, s);
        }
    }
    puts("-1");
}
