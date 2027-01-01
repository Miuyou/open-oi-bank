#include <bits/stdc++.h>
using namespace std;
struct Group
{
    int c, l, r;
};
map<int, Group> a;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        ++a[x].c;
    }
    int last = -1, rest = 0, ans = 0;
    for (auto &[x, g] : a)
    {
        int k = (x == last + 1 ? min(rest, g.c) : 0);
        ans += k;
        rest = g.l = g.c - k;
        last = x;
    }
    cout << ans << "\n";
    last = -1;
    for (auto it = a.rbegin(); it != a.rend(); ++it)
    {
        int x = it->first;
        auto &g = it->second;
        int k = (x == last - 1 ? min(rest, g.c) : 0);
        rest = g.r = g.c - k;
        last = x;
    }
    while (q--)
    {
        int x;
        cin >> x;
        auto i = a.find(x), j = a.find(x + 1);
        if (i == a.end() || j == a.end())
        {
            cout << "0 0\n";
            continue;
        }
        int u = i->second.l, v = j->second.r;
        int c = min(i->second.c, j->second.c);
        cout << min(u, v) << " " << min(c, max(u, v)) << "\n";
    }
}
