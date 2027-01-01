#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
map<int, pii> row, col;
int x[200005], y[200005];
void add(map<int, pii> &a, int t, int v)
{
    if (!a.count(t))
        a[t] = {v, v};
    else
    {
        a[t].first = min(a[t].first, v);
        a[t].second = max(a[t].second, v);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        add(row, y[i], x[i]);
        add(col, x[i], y[i]);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r] = row[y[i]];
        auto [b, t] = col[x[i]];
        int u = max(x[i] - l, r - x[i]), v = max(y[i] - b, t - y[i]);
        ans = max(ans, 1LL * u * v);
    }
    cout << ans;
}
