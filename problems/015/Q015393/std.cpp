#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N], fa[N], f[N], g[N], cnt[2 * N], tot;
map<pair<int, int>, int> id;
int getId(int x, int y)
{
    int &v = id[{x, y}];
    if (!v)
        v = ++tot;
    return v;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> r[i];
        if (l[i])
            fa[l[i]] = i;
        if (r[i])
            fa[r[i]] = i;
    }
    int root = 1;
    while (fa[root])
        root = fa[root];
    vector<int> ord = {root};
    for (int i = 0; i < n; ++i)
    {
        int x = ord[i];
        if (l[x])
            ord.push_back(l[x]);
        if (r[x])
            ord.push_back(r[x]);
    }
    long long ans = 0;
    for (int i = n - 1; i >= 0; --i)
    {
        int x = ord[i];
        f[x] = getId(f[l[x]], f[r[x]]);
        g[x] = getId(g[r[x]], g[l[x]]);
        if (f[x] != g[x])
            ans += cnt[g[x]];
        ++cnt[f[x]];
    }
    cout << ans;
}
