#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 20], rs[N * 20], cnt[N * 20], root[N], tot;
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
int kth(int p, int q, int l, int r, int k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int freeCnt = mid - l + 1 - (cnt[ls[q]] - cnt[ls[p]]);
    if (k <= freeCnt)
        return kth(ls[p], ls[q], l, mid, k);
    return kth(rs[p], rs[q], mid + 1, r, k - freeCnt);
}
int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        root[i] = insert(root[i - 1], 1, 2 * n, x);
    }
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        int l = (x + s) % n + 1, r = (y + s) % n + 1;
        if (l > r)
            swap(l, r);
        s = kth(root[l - 1], root[r], 1, 2 * n, k);
        printf("%d\n", s);
    }
}
