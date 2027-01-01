#include <bits/stdc++.h>
using namespace std;
long long l, r, best;
int solve(long long x, long long w)
{
    if (x + w <= l || r <= x)
        return 0;
    if (l <= x && x + w <= r)
    {
        best = max(best, w);
        return 1;
    }
    return solve(x, w / 2) + solve(x + w / 2, w / 2);
}
int main()
{
    int h, q;
    cin >> h >> q;
    while (q--)
    {
        scanf("%lld%lld", &l, &r);
        best = 0;
        int ans = solve(0, 1LL << h);
        printf("%d %lld\n", ans, best);
    }
}
