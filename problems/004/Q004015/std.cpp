#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int B = 16;
struct Node
{
    int son[2], cnt, diff;
} tr[N * (B + 1)];
int root[N], tot;
int change(int old, int i, int x, int d)
{
    int p = ++tot;
    tr[p] = tr[old];
    if (i < 0)
    {
        tr[p].cnt = max(0, tr[p].cnt + d);
        tr[p].diff = tr[p].cnt > 0;
        return p;
    }
    int b = x >> i & 1;
    tr[p].son[b] = change(tr[old].son[b], i - 1, x, d);
    tr[p].diff = tr[tr[p].son[0]].diff + tr[tr[p].son[1]].diff;
    return p;
}
int query(int p, int x)
{
    if (tr[p].diff == 1 << B)
        return 1 << B;
    int ans = 0;
    for (int i = B - 1; i >= 0; --i)
    {
        int b = x >> i & 1;
        if (tr[tr[p].son[b]].diff == 1 << i)
        {
            ans += 1 << i;
            b ^= 1;
        }
        p = tr[p].son[b];
    }
    return ans;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x;
        scanf("%d%d%d", &op, &v, &x);
        if (op == 3)
        {
            root[i] = root[v];
            printf("%d\n", query(root[v], x));
        }
        else
            root[i] = change(root[v], B - 1, x, op == 1 ? 1 : -1);
    }
}
