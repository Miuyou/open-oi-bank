#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct BIT
{
    vector<int> b;
    vector<int> f;
    void build()
    {
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        f.resize(b.size() + 1);
    }
    void add(int y, int d)
    {
        int x = lower_bound(b.begin(), b.end(), y) - b.begin() + 1;
        for (int i = x; i < (int)f.size(); i += i & -i)
            f[i] += d;
    }
    int query(int y)
    {
        int x = upper_bound(b.begin(), b.end(), y) - b.begin();
        int s = 0;
        for (int i = x; i; i -= i & -i)
            s += f[i];
        return s;
    }
} tr[N];
struct Event
{
    int x, y, d;
};
int n, a[N], pre[N];
set<int> pos[N];
vector<Event> events;
void put(int x, int y, int d)
{
    events.push_back({x, y, d});
    if (d == 1)
    {
        for (int i = x; i <= n; i += i & -i)
            tr[i].b.push_back(y);
    }
}
void replacePre(int x, int y)
{
    put(x, pre[x], -1);
    pre[x] = y;
    put(x, y, 1);
}
void change(int x, int c)
{
    if (a[x] == c)
        return;
    auto &old = pos[a[x]];
    auto it = old.erase(old.find(x));
    if (it != old.end())
        replacePre(*it, pre[x]);
    auto &now = pos[c];
    it = now.insert(x).first;
    int p = it == now.begin() ? 0 : *prev(it);
    replacePre(x, p);
    if (next(it) != now.end())
        replacePre(*next(it), x);
    a[x] = c;
}
int query(int x, int y)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += tr[i].query(y);
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        auto &s = pos[a[i]];
        pre[i] = s.empty() ? 0 : *s.rbegin();
        s.insert(i);
        put(i, pre[i], 1);
    }
    while (q--)
    {
        int t, x, y;
        scanf("%d%d%d", &t, &x, &y);
        if (t == 1)
            change(x, y);
        else
            put(x, y, 0);
    }
    for (int i = 1; i <= n; ++i)
        tr[i].build();
    for (auto t : events)
    {
        if (t.d)
        {
            for (int i = t.x; i <= n; i += i & -i)
                tr[i].add(t.y, t.d);
        }
        else
            printf("%d\n", query(t.y, t.x - 1) - query(t.x - 1, t.x - 1));
    }
}
