#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using point = pair<int, int>;
point put(int i, int d, int r, int c)
{
    if (i == 0)
        return {c, r};
    if (i == 1)
        return {r + d, c};
    if (i == 2)
        return {r + d, c + d};
    return {d + 1 - c, 2 * d + 1 - r};
}
struct box
{
    int x, y, u, v;
};
box query(int n, ll l, ll r)
{
    if (l == 0 && r == 1LL * n * n - 1)
        return {1, 1, n, n};
    int d = n / 2;
    ll s = 1LL * d * d;
    box ans = {n, n, 1, 1};
    for (int i = 0; i < 4; ++i)
    {
        ll a = max(l, i * s), b = min(r, (i + 1) * s - 1);
        if (a > b)
            continue;
        auto [x, y, u, v] = query(d, a - i * s, b - i * s);
        auto [x1, y1] = put(i, d, x, y);
        auto [x2, y2] = put(i, d, u, v);
        ans.x = min(ans.x, min(x1, x2));
        ans.y = min(ans.y, min(y1, y2));
        ans.u = max(ans.u, max(x1, x2));
        ans.v = max(ans.v, max(y1, y2));
    }
    return ans;
}
int main()
{
    int h, q;
    cin >> h >> q;
    while (q--)
    {
        ll l, r;
        scanf("%lld%lld", &l, &r);
        auto [x, y, u, v] = query(1 << h, l - 1, r - 1);
        printf("%d %d %d %d\n", x, y, u, v);
    }
}
