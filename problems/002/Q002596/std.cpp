#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long s[N * 4], val[N * 4], tag[N * 4];
bool flag[N * 4];
void build(int p, int l, int r)
{
    if (l == r)
    {
        scanf("%lld", &s[p]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    s[p] = s[p * 2] + s[p * 2 + 1];
}
void setval(int p, int len, long long v)
{
    s[p] = v * len;
    val[p] = v;
    tag[p] = 0;
    flag[p] = 1;
}
void add(int p, int len, long long v)
{
    s[p] += v * len;
    tag[p] += v;
}
void down(int p, int l, int r)
{
    int mid = (l + r) / 2;
    if (flag[p])
    {
        setval(p * 2, mid - l + 1, val[p]);
        setval(p * 2 + 1, r - mid, val[p]);
        flag[p] = 0;
    }
    if (tag[p])
    {
        add(p * 2, mid - l + 1, tag[p]);
        add(p * 2 + 1, r - mid, tag[p]);
        tag[p] = 0;
    }
}
void change(int p, int l, int r, int x, int y, int op, int v)
{
    if (x <= l && r <= y)
    {
        if (op == 1)
            setval(p, r - l + 1, v);
        else
            add(p, r - l + 1, v);
        return;
    }
    down(p, l, r);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, y, op, v);
    if (y > mid)
        change(p * 2 + 1, mid + 1, r, x, y, op, v);
    s[p] = s[p * 2] + s[p * 2 + 1];
}
long long query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return s[p];
    down(p, l, r);
    int mid = (l + r) / 2;
    long long ans = 0;
    if (x <= mid)
        ans += query(p * 2, l, mid, x, y);
    if (y > mid)
        ans += query(p * 2 + 1, mid + 1, r, x, y);
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 3)
            printf("%lld\n", query(1, 1, n, l, r));
        else
        {
            scanf("%d", &v);
            change(1, 1, n, l, r, op, v);
        }
    }
}
