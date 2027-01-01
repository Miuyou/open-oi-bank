#include <bits/stdc++.h>
using namespace std;
struct Step
{
    int line, val, id;
} a[200005];
struct Query
{
    int p, line, x, id;
} b[200005];
set<int> seen[200005];
int ans[200005];

bool cmpStep(Step x, Step y)
{
    return x.val > y.val;
}
bool cmpQuery(Query u, Query v)
{
    return u.x > v.x;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].line >> a[i].val;
        a[i].id = i;
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> b[i].p >> b[i].line >> b[i].x;
        b[i].id = i;
    }
    sort(a + 1, a + n + 1, cmpStep);
    sort(b + 1, b + q + 1, cmpQuery);
    int j = 1;
    for (int i = 1; i <= q; ++i)
    {
        while (j <= n && a[j].val >= b[i].x)
        {
            seen[a[j].line].insert(a[j].id);
            ++j;
        }
        auto &s = seen[b[i].line];
        auto it = s.upper_bound(b[i].p);
        if (it != s.end())
            ans[b[i].id] = *it;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
