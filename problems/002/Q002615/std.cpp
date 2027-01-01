#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long s[N * 4];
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
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        s[p] = v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v);
    else
        change(p * 2 + 1, mid + 1, r, x, v);
    s[p] = s[p * 2] + s[p * 2 + 1];
}
long long erase(int p, int l, int r, int x, int y)
{
    if (!s[p])
        return 0;
    if (l == r)
    {
        long long v = s[p] & -s[p];
        s[p] -= v;
        return v;
    }
    int mid = (l + r) / 2;
    long long ans = 0;
    if (x <= mid)
        ans += erase(p * 2, l, mid, x, y);
    if (y > mid)
        ans += erase(p * 2 + 1, mid + 1, r, x, y);
    s[p] = s[p * 2] + s[p * 2 + 1];
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
            change(1, 1, n, x, y);
        else
            printf("%lld\n", erase(1, 1, n, x, y));
    }
}
