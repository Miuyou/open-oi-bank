#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int a[N], c[4 * N][20], tag[4 * N], cnt[20];
void pull(int p)
{
    for (int i = 0; i < 20; ++i)
        c[p][i] = c[p * 2][i] + c[p * 2 + 1][i];
}
void change(int p, int len, int v)
{
    tag[p] ^= v;
    for (int i = 0; i < 20; ++i)
        if (v >> i & 1)
            c[p][i] = len - c[p][i];
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        for (int i = 0; i < 20; ++i)
            c[p][i] = a[l] >> i & 1;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void work(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        if (v >= 0)
            change(p, r - l + 1, v);
        else
            for (int i = 0; i < 20; ++i)
                cnt[i] += c[p][i];
        return;
    }
    int m = (l + r) / 2;
    if (tag[p])
    {
        change(p * 2, m - l + 1, tag[p]);
        change(p * 2 + 1, r - m, tag[p]);
        tag[p] = 0;
    }
    if (x <= m)
        work(p * 2, l, m, x, y, v);
    if (y > m)
        work(p * 2 + 1, m + 1, r, x, y, v);
    if (v >= 0)
        pull(p);
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    build(1, 1, n);
    while (q--)
    {
        int op, l, r, x;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            scanf("%d", &x);
            work(1, 1, n, l, r, x);
        }
        else
        {
            fill(cnt, cnt + 20, 0);
            work(1, 1, n, l, r, -1);
            int ans = 0;
            for (int i = 19; i >= 0; --i)
                if (cnt[i] & 1)
                {
                    ans = cnt[i];
                    break;
                }
            printf("%d\n", ans);
        }
    }
}
