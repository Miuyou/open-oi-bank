#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], d[N], root[N];
int v[N];
int fa[N], c[N];
bool before(int x, int y)
{
    if (v[x] != v[y])
        return v[x] > v[y];
    return x < y;
}
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (before(y, x))
        swap(x, y);
    r[x] = meld(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &fa[i], &v[i], &c[i]);
        root[i] = i;
        d[i] = 1;
    }
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        if (c[i])
        {
            int p = root[i];
            ans += v[p];
            root[i] = meld(l[p], r[p]);
        }
        int x = fa[i];
        if (x)
            root[x] = meld(root[x], root[i]);
    }
    cout << ans;
}
