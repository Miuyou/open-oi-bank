#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct node
{
    long long x;
    int cnt;
};
node solve(node u, node v, int a, int b, int tot)
{
    if (!a)
        return {b, tot};
    if (a < 0)
        u = v;
    return {a * u.x + b, u.cnt};
}
int main()
{
    int n, tot = 1;
    cin >> n;
    node l = {0, 1}, r = {0, 1};
    while (n--)
    {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        node x = solve(l, r, a, b, tot), y = solve(l, r, c, d, tot);
        node u = solve(r, l, a, b, tot), v = solve(r, l, c, d, tot);
        if (x.x == y.x)
            x.cnt = (x.cnt + y.cnt) % mod;
        if (u.x == v.x)
            u.cnt = (u.cnt + v.cnt) % mod;
        l = x.x <= y.x ? x : y;
        r = u.x >= v.x ? u : v;
        tot = tot * 2 % mod;
    }
    cout << r.x << " " << r.cnt;
}
