#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int l[N], r[N], d[N], root[N];
long long v[N];
bool before(int x, int y)
{
    if (v[x] != v[y])
        return v[x] < v[y];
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
long long pop(int x)
{
    int p = root[x];
    root[x] = meld(l[p], r[p]);
    return v[p];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &v[i]);
        root[i] = i;
        d[i] = 1;
    }
    int tot = n;
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            root[x] = meld(root[x], root[y]);
            root[y] = 0;
        }
        else
        {
            long long cost = 0;
            while (y-- && (l[root[x]] || r[root[x]]))
            {
                long long a = pop(x), b = pop(x);
                v[++tot] = a + b;
                d[tot] = 1;
                cost += a + b;
                root[x] = meld(root[x], tot);
            }
            printf("%lld %lld\n", cost, v[root[x]]);
        }
    }
}
