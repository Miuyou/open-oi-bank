#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, k, a[N];
pair<int, int> b[2][N];
struct Item
{
    int d, x, y, t, p;
    bool operator<(const Item &v) const
    {
        if (d != v.d)
            return d > v.d;
        if (x != v.x)
            return x > v.x;
        return y > v.y;
    }
};
priority_queue<Item> q;
void add(int i, int t, int p)
{
    if (p > m)
        return;
    int v = t ? -b[t][p].first : b[t][p].first;
    q.push({abs(a[i] - v), i, b[t][p].second, t, p});
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
    {
        int x;
        cin >> x;
        b[0][j] = {x, j};
        b[1][j] = {-x, j};
    }
    for (int t = 0; t < 2; ++t)
        sort(b[t] + 1, b[t] + m + 1);
    for (int i = 1; i <= n; ++i)
    {
        int p = lower_bound(b[0] + 1, b[0] + m + 1, make_pair(a[i], 0)) - b[0];
        int r = upper_bound(b[1] + 1, b[1] + m + 1, make_pair(-a[i], m)) - b[1];
        add(i, 0, p);
        add(i, 1, r);
    }
    while (k--)
    {
        Item v = q.top();
        q.pop();
        cout << v.x << " " << v.y << "\n";
        add(v.x, v.t, v.p + 1);
    }
}
