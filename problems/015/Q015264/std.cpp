#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int fa[N], sz[N], root[N], l[N], r[N], d[N];
ll t[N], w[N], tag[N];
int findroot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findroot(fa[x]);
}
void add(int p, ll x)
{
    if (!p)
        return;
    t[p] += x;
    tag[p] += x;
}
void push(int p)
{
    add(l[p], tag[p]);
    add(r[p], tag[p]);
    tag[p] = 0;
}
int join(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (t[x] > t[y])
        swap(x, y);
    push(x);
    r[x] = join(r[x], y);
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> t[i] >> w[i];
        fa[i] = root[i] = i;
        sz[i] = d[i] = 1;
    }
    while (q--)
    {
        int op, x;
        ll loss = 0;
        cin >> op >> x;
        x = findroot(x);
        if (op == 1)
        {
            int y;
            cin >> y;
            y = findroot(y);
            if (x != y)
            {
                if (sz[x] < sz[y])
                    swap(x, y);
                fa[y] = x;
                sz[x] += sz[y];
                root[x] = join(root[x], root[y]);
            }
        }
        else
        {
            ll v;
            cin >> v;
            add(root[x], v);
            while (root[x] && t[root[x]] <= 0)
            {
                int p = root[x];
                loss += w[p];
                push(p);
                root[x] = join(l[p], r[p]);
            }
        }
        cout << loss << " " << t[root[x]] << "\n";
    }
}
