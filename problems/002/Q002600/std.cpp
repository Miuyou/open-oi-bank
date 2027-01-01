#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
ll s[N], sum[4 * N];
int m, tag[4 * N];
ll prefix(int x)
{
    return x / m * s[m] + s[x % m];
}
void apply(int p, int l, int r, int d)
{
    tag[p] = d + 1;
    sum[p] = prefix(r + d) - prefix(l - 1 + d);
}
void push(int p, int l, int r)
{
    if (!tag[p])
        return;
    int mid = (l + r) / 2;
    apply(p * 2, l, mid, tag[p] - 1);
    apply(p * 2 + 1, mid + 1, r, tag[p] - 1);
    tag[p] = 0;
}
void update(int p, int l, int r, int x, int y, int d)
{
    if (x <= l && r <= y)
    {
        apply(p, l, r, d);
        return;
    }
    push(p, l, r);
    int mid = (l + r) / 2;
    if (x <= mid)
        update(p * 2, l, mid, x, y, d);
    if (y > mid)
        update(p * 2 + 1, mid + 1, r, x, y, d);
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
ll query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return sum[p];
    push(p, l, r);
    int mid = (l + r) / 2;
    ll ans = 0;
    if (x <= mid)
        ans += query(p * 2, l, mid, x, y);
    if (y > mid)
        ans += query(p * 2 + 1, mid + 1, r, x, y);
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
    }
    while (q--)
    {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
        {
            int p;
            scanf("%d", &p);
            update(1, 1, n, l, r, ((p - l) % m + m) % m);
        }
        else
            printf("%lld\n", query(1, 1, n, l, r));
    }
}
