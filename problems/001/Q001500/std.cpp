#include <bits/stdc++.h>
using namespace std;
const int P = 1000000007;
struct node
{
    long long cost, ways;
} f[42];
long long l, r;
node join(node a, node b)
{
    return {a.cost + b.cost, a.ways * b.ways % P};
}
node solve(long long x, int h)
{
    long long y = x + (1LL << h);
    if (y <= l || x >= r)
        return {0, 1};
    if (l <= x && y <= r)
        return f[h];
    return join(solve(x, h - 1), solve((x + y) / 2, h - 1));
}
int main()
{
    int h, q;
    cin >> h >> q;
    for (int i = 0; i <= h; ++i)
    {
        cin >> f[i].cost;
        f[i].ways = 1;
        if (!i)
            continue;
        node t = join(f[i - 1], f[i - 1]);
        if (t.cost < f[i].cost)
            f[i] = t;
        else if (t.cost == f[i].cost)
            f[i].ways = (t.ways + 1) % P;
    }
    while (q--)
    {
        scanf("%lld%lld", &l, &r);
        node t = solve(0, h);
        printf("%lld %lld\n", t.cost, t.ways);
    }
}
