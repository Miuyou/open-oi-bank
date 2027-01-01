#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int ls[N * 19], rs[N * 19], cnt[N * 19], root[N], pos[N], tot;
pair<int, int> a[N];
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
    int c = cnt[ls[q]] - cnt[ls[p]];
    if (k <= c)
        return kth(ls[p], ls[q], l, mid, k);
    return kth(rs[p], rs[q], mid + 1, r, k - c);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].first);
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
        pos[a[i].second] = i;
    for (int i = 1; i <= n; ++i)
        root[i] = insert(root[i - 1], 1, n, pos[i]);
    while (q--)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        int x = kth(root[l - 1], root[r], 1, n, k);
        printf("%d %d\n", a[x].first, a[x].second);
    }
}
