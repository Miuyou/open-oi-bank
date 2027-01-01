#include <bits/stdc++.h>
using namespace std;
const int N = 2010;

struct edge
{
    int y, w, c;
};
struct node
{
    int x, k;
    long long d;
    bool operator<(const node &b) const
    {
        return d > b.d;
    }
};
int n, m;
int a[N], b[N];
vector<edge> v[N];
priority_queue<node> q;
long long d[N][101];
void add(int x, int k, long long w)
{
    if (w >= d[x][k])
        return;
    d[x][k] = w;
    q.push({x, k, w});
}

int main()
{
    int K, S;
    cin >> n >> m >> K >> S;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w, c;
        cin >> x >> y >> w >> c;
        v[x].push_back({y, w, c});
        v[y].push_back({x, w, c});
    }
    memset(d, 63, sizeof(d));
    add(1, S, 0);
    while (!q.empty())
    {
        auto [x, k, t] = q.top();
        q.pop();
        if (t != d[x][k])
            continue;
        if (x == n)
        {
            cout << t;
            return 0;
        }
        add(x, min(K, k + a[x]), t + b[x]);
        for (auto [y, w, c] : v[x])
            if (k >= w)
                add(y, k - w, t + c);
    }
    puts("-1");
}
