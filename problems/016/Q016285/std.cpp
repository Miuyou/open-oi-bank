#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct info
{
    int t, b, c[2];
    int diff() const
    {
        return c[1 - b];
    }
};
map<int, info> a[N];
int p[N], s[N], ans[N];
void join(int x, int y)
{
    if (a[x].size() < a[y].size())
    {
        a[x].swap(a[y]);
        swap(s[x], s[y]);
    }
    for (auto &[id, v] : a[y])
    {
        auto &u = a[x][id];
        s[x] -= u.diff();
        u.c[0] += v.c[0];
        u.c[1] += v.c[1];
        if (u.t < v.t)
        {
            u.t = v.t;
            u.b = v.b;
        }
        s[x] += u.diff();
    }
    a[y].clear();
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, t, b;
        cin >> p[i] >> x >> t >> b;
        auto &u = a[i][x];
        u.t = t;
        u.b = b;
        u.c[b] = 1;
    }
    for (int i = n; i >= 1; --i)
    {
        ans[i] = s[i];
        if (p[i])
            join(p[i], i);
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
