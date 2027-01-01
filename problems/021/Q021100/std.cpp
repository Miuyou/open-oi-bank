#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<pair<int, int>> a[N], event;
int d, l[N], r[N];
int first(int i, int u)
{
    int m = a[i].size();
    if (!u)
        return 0;
    if (u > m)
        return d;
    return d - a[i][m - u].first;
}
void add(int i, int x, int y)
{
    int m = a[i].size();
    x = max(x, 0);
    y = min(y, m);
    if (x > y)
        return;
    int p = first(i, x), q = first(i, y + 1);
    if (p < q)
    {
        event.push_back({p, 1});
        event.push_back({q, -1});
    }
}
int main()
{
    int n;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        a[x / d].push_back({x % d, i});
    }
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    int b = 0;
    for (int i = 0; i < n; ++i)
    {
        sort(a[i].begin(), a[i].end());
        int m = a[i].size();
        for (int j = 0; j < m; ++j)
        {
            int id = a[i][j].second;
            int x = max(l[id] - b - 1, 0), y = min(r[id] - b - 1, m - 1);
            if (x > y)
                continue;
            add(i, x - j, y - j);
            add(i, x + m - j, y + m - j);
        }
        b += m;
    }
    sort(event.begin(), event.end());
    int best = 0, ans = 0, sum = 0, m = event.size();
    for (int i = 0; i < m;)
    {
        int s = event[i].first;
        while (i < m && event[i].first == s)
            sum += event[i++].second;
        if (s < d && sum > best)
        {
            best = sum;
            ans = s;
        }
    }
    cout << best << " " << ans << "\n";
}
