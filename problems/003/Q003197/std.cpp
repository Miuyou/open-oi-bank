#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod;
struct Block
{
    ll len, p, s, w;
};
Block join(Block a, Block b)
{
    ll s = (a.s + a.p * b.s) % mod;
    ll w = (a.w + a.p * ((b.w + a.len * b.s) % mod)) % mod;
    return {(a.len + b.len) % mod, a.p * b.p % mod, s, w};
}
int main()
{
    ll a, b, n;
    cin >> a >> b >> n >> mod;
    Block ans = {0, 1 % mod, 0, 0}, base = {1 % mod, b % mod, 1 % mod, 1 % mod};
    while (n)
    {
        if (n & 1)
            ans = join(ans, base);
        base = join(base, base);
        n >>= 1;
    }
    cout << ans.w * a % mod << "\n";
}
