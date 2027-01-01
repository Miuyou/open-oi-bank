#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 31], rs[N * 31], root[N], tot;
long long cnt[N * 31];
int change(int old, int l, int r, int x, int v)
{
    int p = ++tot;
    cnt[p] = cnt[old] + v;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = change(ls[old], l, mid, x, v);
    else
        rs[p] = change(rs[old], mid + 1, r, x, v);
    return p;
}
int kth(int p, int l, int r, long long k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    if (k <= cnt[ls[p]])
        return kth(ls[p], l, mid, k);
    return kth(rs[p], mid + 1, r, k - cnt[ls[p]]);
}
int main()
{
    int U, q;
    cin >> U >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x, w;
        scanf("%d%d", &op, &v);
        int p = root[v];
        if (op == 1)
        {
            scanf("%d%d", &x, &w);
            root[i] = change(p, 1, U, x, w);
        }
        else
        {
            long long k;
            scanf("%lld", &k);
            if (k > cnt[p])
            {
                root[i] = p;
                puts("0");
            }
            else
            {
                x = kth(p, 1, U, k);
                root[i] = change(p, 1, U, x, -1);
                printf("%d\n", x);
            }
        }
    }
}
