#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct DSU
{
    int fa[N], sz[N];
    bool bySize, compress;
    long long total = 0, times = 0;
    int longest = 0;

    void init(int n, bool s, bool c)
    {
        bySize = s;
        compress = c;
        for (int i = 1; i <= n; ++i)
        {
            fa[i] = i;
            sz[i] = 1;
        }
    }

    void record(int d, long long k)
    {
        total += d * k;
        if (d > longest)
        {
            longest = d;
            times = k;
        }
        else if (d == longest)
            times += k;
    }

    int find(int x, int k)
    {
        int u = x, d = 0;
        while (fa[u] != u)
        {
            u = fa[u];
            ++d;
        }
        if (!compress)
        {
            record(d, k);
            return u;
        }
        record(d, 1);
        if (k > 1)
            record(x == u ? 0 : 1, k - 1);
        while (x != u)
        {
            int y = fa[x];
            fa[x] = u;
            x = y;
        }
        return u;
    }

    void join(int x, int y)
    {
        int u = find(x, 1);
        int v = find(y, 1);
        if (u == v)
            return;
        if (bySize && sz[u] > sz[v])
            swap(u, v);
        fa[u] = v;
        sz[v] += sz[u];
    }
} tree[3];

int main()
{
    int n, q;
    cin >> n >> q;
    tree[0].init(n, true, false);
    tree[1].init(n, false, true);
    tree[2].init(n, true, true);
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        for (auto &t : tree)
        {
            if (op == 1)
                t.join(x, y);
            else
                t.find(x, y);
        }
    }
    for (auto &t : tree)
        cout << t.total << " " << t.longest << " " << t.times << "\n";
}
