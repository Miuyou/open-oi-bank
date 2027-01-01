#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N], mn[4 * N], mx[4 * N];
void build(int o, int l, int r)
{
    if (l == r)
    {
        mn[o] = mx[o] = s[l];
        return;
    }
    int mid = (l + r) / 2;
    build(o * 2, l, mid);
    build(o * 2 + 1, mid + 1, r);
    mn[o] = min(mn[o * 2], mn[o * 2 + 1]);
    mx[o] = max(mx[o * 2], mx[o * 2 + 1]);
}
int find_pos(int o, int l, int r, int a, int b, long long x, long long y)
{
    if (b < l || r < a || (x <= mn[o] && mx[o] <= y))
        return 0;
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    int t = find_pos(o * 2, l, mid, a, b, x, y);
    if (t)
        return t;
    return find_pos(o * 2 + 1, mid + 1, r, a, b, x, y);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    build(1, 1, n);
    while (q--)
    {
        int l, r;
        long long x, u, v;
        cin >> l >> r >> x >> u >> v;
        long long t = s[l - 1] - x;
        cout << find_pos(1, 1, n, l, r, u + t, v + t) << "\n";
    }
}
