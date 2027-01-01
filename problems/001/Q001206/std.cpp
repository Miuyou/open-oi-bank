#include <bits/stdc++.h>
using namespace std;
struct Event
{
    int t, id, pos, x, y;
} e[300005];
int fee[100005];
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
    long long daily = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        fee[i] = a * b;
        daily += fee[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        cin >> e[i].t >> e[i].pos >> e[i].x >> e[i].y;
        e[i].id = i;
    }
    int len = m;
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        e[++len] = {l, -i, 0, -1, 0};
        e[++len] = {r, -i, 0, 1, 0};
    }
    sort(e + 1, e + len + 1, cmp);
    int last = 0;
    long long total = 0;
    for (int i = 1; i <= len; ++i)
    {
        Event a = e[i];
        total += daily * (a.t - last);
        last = a.t;
        if (a.pos)
        {
            daily -= fee[a.pos];
            fee[a.pos] = a.x * a.y;
            daily += fee[a.pos];
        }
        else
            ans[-a.id] += a.x * total;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
