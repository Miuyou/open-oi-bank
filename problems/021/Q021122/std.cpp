#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], l[N], r[N];
map<int, set<int>> pos;
set<pair<long long, int>> ans;
long long loss(int i)
{
    return 1LL * (i - l[i]) * (r[i] - i);
}
long long value(int i)
{
    long long v = loss(i) + loss(i + 1);
    if (a[i] == a[i + 1])
        v += 1LL * (i - l[i]) * (r[i + 1] - i - 1);
    return v;
}
void change(int p, int c)
{
    if (a[p] == c)
        return;
    auto &s = pos[c];
    auto it = s.lower_bound(p);
    int x = it == s.begin() ? 0 : *prev(it);
    int y = it == s.end() ? n + 1 : *it;
    set<int> ids;
    for (int u : {p, l[p], r[p], x, y})
    {
        if (1 <= u && u < n)
            ids.insert(u);
        if (1 < u && u <= n)
            ids.insert(u - 1);
    }
    for (int i : ids)
        ans.erase({value(i), i});
    pos[a[p]].erase(p);
    if (l[p])
        r[l[p]] = r[p];
    if (r[p] <= n)
        l[r[p]] = l[p];
    s.insert(p);
    a[p] = c;
    l[p] = x;
    r[p] = y;
    if (x)
        r[x] = p;
    if (y <= n)
        l[y] = p;
    for (int i : ids)
        ans.insert({value(i), i});
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        auto &s = pos[a[i]];
        r[i] = n + 1;
        if (!s.empty())
        {
            l[i] = *s.rbegin();
            r[l[i]] = i;
        }
        s.insert(i);
    }
    for (int i = 1; i < n; ++i)
        ans.insert({value(i), i});
    while (q--)
    {
        int p, c;
        cin >> p >> c;
        change(p, c);
        auto [v, i] = *ans.begin();
        cout << i << " " << v << "\n";
    }
}
