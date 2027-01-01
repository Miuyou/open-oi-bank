#include <bits/stdc++.h>
using namespace std;
struct Card
{
    int a, b;
    long long cost()
    {
        return 1LL * a * b;
    }
} p[100005];
struct Event
{
    int t, id, pos;
    Card x;
} e[200005];
long long ans[100005];

bool cmp(Event a, Event b)
{
    if (a.t != b.t)
        return a.t < b.t;
    return a.id < b.id;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].a >> p[i].b;
        sum += p[i].cost();
    }
    for (int i = 1; i <= m; ++i)
    {
        cin >> e[i].t >> e[i].pos >> e[i].x.a >> e[i].x.b;
        e[i].id = i;
    }
    for (int i = m + 1; i <= m + q; ++i)
    {
        cin >> e[i].t;
        e[i].id = i;
    }
    sort(e + 1, e + m + q + 1, cmp);
    for (int i = 1; i <= m + q; ++i)
    {
        int k = e[i].pos;
        if (k)
        {
            sum -= p[k].cost();
            p[k] = e[i].x;
            sum += p[k].cost();
        }
        else
            ans[e[i].id - m] = sum;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
