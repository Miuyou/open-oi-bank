#include <bits/stdc++.h>
using namespace std;
const int N = 800010;
long long s[N], mx[N];
void up(int p)
{
    s[p] = s[p * 2] + s[p * 2 + 1];
    mx[p] = max(mx[p * 2], s[p * 2] + mx[p * 2 + 1]);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> s[p];
        mx[p] = s[p];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    up(p);
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        s[p] = mx[p] = v;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x, v);
    else
        change(p * 2 + 1, m + 1, r, x, v);
    up(p);
}
int get(int p, int l, int r, int x, long long &k)
{
    if (l >= x && mx[p] < k)
    {
        k -= s[p];
        return 0;
    }
    if (l == r)
        return l;
    int m = (l + r) / 2, t = 0;
    if (x <= m)
        t = get(p * 2, l, m, x, k);
    if (t)
        return t;
    return get(p * 2 + 1, m + 1, r, x, k);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int t, x;
        long long y;
        cin >> t >> x >> y;
        if (t == 1)
            change(1, 1, n, x, y);
        else
            cout << get(1, 1, n, x, y) << '\n';
    }
}
