#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], q[N];
int n, c[N], l[N], a[N], tot, last[N], t[N], ans[N];
void dfs(int x)
{
    l[x] = ++tot;
    a[tot] = c[x];
    for (auto y : v[x])
        dfs(y);
    q[tot].push_back(x);
}
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
        t[x] += w;
}
int get(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += t[x];
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    dfs(1);
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        if (last[x])
            add(last[x], -1);
        last[x] = i;
        add(i, 1);
        for (auto y : q[i])
            ans[y] = get(i) - get(l[y] - 1);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
