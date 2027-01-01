#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int pre[N * 4], suf[N * 4], mx[N * 4], tag[N * 4];
void cover(int p, int l, int r, int v)
{
    tag[p] = v;
    pre[p] = suf[p] = v == 1 ? r - l + 1 : 0;
    mx[p] = v == 1 ? r - l + 1 - (l % 2 == 0) : 0;
}
void down(int p, int l, int r)
{
    if (!tag[p])
        return;
    int mid = (l + r) / 2;
    cover(p * 2, l, mid, tag[p]);
    cover(p * 2 + 1, mid + 1, r, tag[p]);
    tag[p] = 0;
}
void change(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        cover(p, l, r, v);
        return;
    }
    down(p, l, r);
    int mid = (l + r) / 2, a = p * 2, b = a + 1;
    if (x <= mid)
        change(a, l, mid, x, y, v);
    if (y > mid)
        change(b, mid + 1, r, x, y, v);
    pre[p] = pre[a];
    suf[p] = suf[b];
    if (pre[a] == mid - l + 1)
        pre[p] += pre[b];
    if (suf[b] == r - mid)
        suf[p] += suf[a];
    int z = mid - suf[a] + 1;
    if (z % 2 == 0)
        z++;
    mx[p] = max(max(mx[a], mx[b]), mid + pre[b] - z + 1);
}
int get(int p, int l, int r, int k)
{
    if (l == r)
        return l;
    down(p, l, r);
    int mid = (l + r) / 2;
    if (mx[p * 2] >= k)
        return get(p * 2, l, mid, k);
    int z = mid - suf[p * 2] + 1;
    if (z % 2 == 0)
        z++;
    if (z + k - 1 <= mid + pre[p * 2 + 1])
        return z;
    return get(p * 2 + 1, mid + 1, r, k);
}
int main()
{
    int n, q;
    cin >> n >> q;
    cover(1, 1, n, 1);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            if (mx[1] < x)
            {
                puts("0");
                continue;
            }
            int k = get(1, 1, n, x);
            printf("%d\n", k);
            change(1, 1, n, k, k + x - 1, 2);
        }
        else
        {
            scanf("%d", &y);
            change(1, 1, n, x, y, 1);
        }
    }
}
