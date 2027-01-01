#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int rt, l[N], r[N];

int w[N], s[N], a[N], b[N], ans, cnt, tot;
map<array<int, 3>, int> id;
int get(int x, int y, int z)
{
    int &t = id[{x, y, z}];
    if (!t)
        t = ++tot;
    return t;
}
void dfs(int x)
{
    if (!x)
        return;
    dfs(l[x]);
    dfs(r[x]);
    s[x] = s[l[x]] + s[r[x]] + 1;
    a[x] = get(w[x], a[l[x]], a[r[x]]);
    b[x] = get(w[x], b[r[x]], b[l[x]]);
    if (a[x] != b[x])
        return;
    if (s[x] > ans)
    {
        ans = s[x];
        cnt = 0;
    }
    if (s[x] == ans)
        cnt++;
}
int main()
{
    cin >> n >> rt;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    dfs(rt);
    cout << ans << " " << cnt;
}
