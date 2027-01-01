#include <bits/stdc++.h>
using namespace std;
struct Block
{
    int p, s;
};
Block join(Block x, Block y, int m)
{
    return {(int)(1LL * x.p * y.p % m), (int)((x.s + 1LL * x.p * y.s) % m)};
}
Block calc(int a, long long n, int m)
{
    Block ans = {1 % m, 0}, b = {a % m, 1 % m};
    while (n)
    {
        if (n & 1)
            ans = join(ans, b, m);
        b = join(b, b, m);
        n >>= 1;
    }
    return ans;
}
int main()
{
    long long n;
    int a, m;
    cin >> n >> a >> m;
    long long w = 1 % m, ans = 0;
    for (long long l = 1, h; l <= n; l = h + 1)
    {
        long long v = n / l;
        h = n / v;
        Block b = calc(a, h - l + 1, m);
        ans = (ans + v % m * w % m * b.s) % m;
        w = w * b.p % m;
    }
    cout << ans << '\n';
}
