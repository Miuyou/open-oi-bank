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
point at(int n, ll k)
{
    if (n == 1)
        return {1, 1};
    int d = n / 2;
    ll s = 1LL * d * d;
    auto [r, c] = at(d, k % s);
    return put(k / s, d, r, c);
}
ll order(int n, int r, int c)
{
    if (n == 1)
        return 0;
    int d = n / 2;
    ll s = 1LL * d * d;
    if (c <= d)
    {
        if (r <= d)
            return order(d, c, r);
        return s + order(d, r - d, c);
    }
    if (r > d)
        return 2 * s + order(d, r - d, c - d);
    return 3 * s + order(d, 2 * d + 1 - c, d + 1 - r);
}
int main()
{
    int h, q;
    cin >> h >> q;
    int n = 1 << h;
    while (q--)
    {
        char op;
        scanf(" %c", &op);
        if (op == 'K')
        {
            ll k;
            scanf("%lld", &k);
            auto [r, c] = at(n, k - 1);
            printf("%d %d\n", r, c);
        }
        else
        {
            int r, c;
            scanf("%d%d", &r, &c);
            printf("%lld\n", order(n, r, c) + 1);
        }
    }
}
