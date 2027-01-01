#include <bits/stdc++.h>
using namespace std;
const int N = 800010;
int mx[N], se[N], cnt[N], num;
long long sum;
void up(int p)
{
    int x = p * 2, y = x + 1;
    mx[p] = max(mx[x], mx[y]);
    se[p] = max(mx[x] == mx[p] ? se[x] : mx[x], mx[y] == mx[p] ? se[y] : mx[y]);
    cnt[p] = (mx[x] == mx[p] ? cnt[x] : 0) + (mx[y] == mx[p] ? cnt[y] : 0);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> mx[p];
        se[p] = -1;
        cnt[p] = 1;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    up(p);
}
void cut(int p, int l, int r, int x, int y, int h)
{
    if (mx[p] <= h)
        return;
    if (x <= l && r <= y && se[p] < h)
    {
        num += cnt[p];
        sum += 1LL * cnt[p] * (mx[p] - h);
        mx[p] = h;
        return;
    }
    int m = (l + r) / 2;
    mx[p * 2] = min(mx[p * 2], mx[p]);
    mx[p * 2 + 1] = min(mx[p * 2 + 1], mx[p]);
    if (x <= m)
        cut(p * 2, l, m, x, y, h);
    if (y > m)
        cut(p * 2 + 1, m + 1, r, x, y, h);
    up(p);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int l, r, h;
        cin >> l >> r >> h;
        sum = num = 0;
        cut(1, 1, n, l, r, h);
        cout << num << ' ' << sum << '\n';
    }
}
