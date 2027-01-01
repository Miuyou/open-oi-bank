#include <bits/stdc++.h>
using namespace std;
struct Block
{
    long long p, l, r, s;
};
int m;
Block join(Block a, Block b)
{
    return {a.p * b.p % m, (a.l + a.p * b.l) % m,
            (b.r + a.r * b.p) % m, (a.s + b.s + a.r * b.l) % m};
}
int main()
{
    int n;
    long long k;
    scanf("%d%lld%d", &n, &k, &m);
    Block ans = {1 % m, 0, 0, 0}, b = ans;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        x = (x % m + m) % m;
        b = join(b, {x, x, x, x});
    }
    while (k)
    {
        if (k & 1)
            ans = join(ans, b);
        b = join(b, b);
        k >>= 1;
    }
    cout << ans.s;
}
