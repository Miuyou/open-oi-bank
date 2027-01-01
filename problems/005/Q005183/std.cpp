#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int lim)
{
    for (int i = 1; i <= lim; ++i)
        fa[i] = i, sz[i] = 1;
}

map<int, int> c[N];
int main()
{
    cin >> n >> q;
    init(n);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        c[i][a] = 1;
    }
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        x = get(x);
        if (op == 2)
        {
            auto it = c[x].find(y);
            cout << (it == c[x].end() ? 0 : it->second) << " " << c[x].size() << "\n";
            continue;
        }
        y = get(y);
        if (x == y)
            continue;
        if (sz[x] < sz[y])
            swap(x, y);
        for (auto [k, v] : c[y])
            c[x][k] += v;
        c[y].clear();
        join(x, y);
    }
}
