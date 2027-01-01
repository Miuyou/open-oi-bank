#include <bits/stdc++.h>
using namespace std;
struct Event
{
    int t, type, id;
} e[300005];

struct Card
{
    int l, r, pos, a, b;
    long long cost()
    {
        return 1LL * a * b;
    }
} p[100005];
vector<int> st[100005];
long long base[100005], cur[100005], ans[100005];

bool cmp(Event a, Event b)
{
    if (a.t != b.t)
        return a.t < b.t;
    if (a.type != b.type)
        return a.type < b.type;
    return a.id < b.id;
}
int main()
{
    int n, m, q, len = 0;
    cin >> n >> m >> q;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        base[i] = cur[i] = 1LL * a * b;
        sum += base[i];
    }
    for (int i = 1; i <= m; ++i)
    {
        Card &a = p[i];
        cin >> a.l >> a.r >> a.pos >> a.a >> a.b;
        e[++len] = {a.l, 1, i};
        e[++len] = {a.r, 0, i};
    }
    for (int i = 1; i <= q; ++i)
    {
        int d;
        cin >> d;
        e[++len] = {d, 2, i};
    }
    sort(e + 1, e + len + 1, cmp);
    for (int i = 1; i <= len; ++i)
    {
        int id = e[i].id;
        if (e[i].type == 2)
        {
            ans[id] = sum;
            continue;
        }
        int j = p[id].pos;
        sum -= cur[j];
        if (e[i].type == 1)
            st[j].push_back(id);
        while (!st[j].empty() && p[st[j].back()].r <= e[i].t)
            st[j].pop_back();
        cur[j] = st[j].empty() ? base[j] : p[st[j].back()].cost();
        sum += cur[j];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
