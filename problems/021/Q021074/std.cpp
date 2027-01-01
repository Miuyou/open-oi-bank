#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, c[N], dep[N], l[N], r[N], t[N], tim;
vector<int> e[N];
struct route
{
    int x, y;
    bool operator<(const route &b) const
    {
        return dep[x] > dep[b.x];
    }
} a[N];
void dfs(int x)
{
    l[x] = ++tim;
    for (int y : e[x])
    {
        dep[y] = dep[x] + 1;
        dfs(y);
    }
    r[x] = tim;
}
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        t[x] += v;
}
int query(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += t[x];
    return s;
}
int main()
{
    cin >> n >> m;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        e[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= m; ++i)
        cin >> a[i].x >> a[i].y;
    dfs(1);
    sort(a + 1, a + m + 1);
    string s(n, '0');
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        auto [x, y] = a[i];
        if (query(l[y]))
            continue;
        s[x - 1] = '1';
        ans += c[x];
        add(l[x], 1);
        add(r[x] + 1, -1);
    }
    cout << ans << "\n"
         << s << "\n";
}
