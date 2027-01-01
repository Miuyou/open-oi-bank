#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 19], rs[N * 19], cnt[N * 19], root[N], tot;
int insert(int old, int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = cnt[old] + 1;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = insert(ls[old], l, mid, x);
    else
        rs[p] = insert(rs[old], mid + 1, r, x);
    return p;
}
pair<int, int> kth(int p, int q, int l, int r, int k)
{
    if (l == r)
        return {l, cnt[q] - cnt[p]};
    int mid = (l + r) / 2;
    int c = cnt[rs[q]] - cnt[rs[p]];
    if (k <= c)
        return kth(rs[p], rs[q], mid + 1, r, k);
    return kth(ls[p], ls[q], l, mid, k - c);
}
int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        root[i] = insert(root[i - 1], 1, n, x);
    }
    while (q--)
    {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        int l = (x + s) % n + 1, r = (y + s) % n + 1, k = (z + s) % n + 1;
        if (l > r)
            swap(l, r);
        if (k > r - l + 1)
        {
            printf("0 0\n");
            s = 0;
            continue;
        }
        auto v = kth(root[l - 1], root[r], 1, n, k);
        printf("%d %d\n", v.first, v.second);
        s = v.first;
    }
}
