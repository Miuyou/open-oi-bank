#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], sz[N], d[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    int y = fa[x];
    fa[x] = get(y);
    d[x] += d[y];
    return fa[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        fa[i] = i, sz[i] = 1;
    while (q--)
    {
        int op, x, y;
        cin >> op >> x;
        int u = get(x);
        if (op == 2)
            cout << d[x] + 1 << " " << sz[u] - d[x] - 1 << "\n";
        else
        {
            cin >> y;
            int v = get(y);
            if (u == v)
                continue;
            fa[u] = v;
            d[u] = sz[v];
            sz[v] += sz[u];
        }
    }
}
