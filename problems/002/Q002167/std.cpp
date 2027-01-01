#include <bits/stdc++.h>
using namespace std;
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
int main()
{
    long long a, b, u, v, l, r, t;
    cin >> a >> b >> u >> v >> l >> r >> t;
    if (u == v)
    {
        long long d = abs(a - b);
        cout << (min(d, 360 - d) == t ? "INF" : "0") << "\n";
        return 0;
    }
    l = a - b + (u - v) * l;
    r = a - b + (u - v) * r;
    if (l > r)
        swap(l, r);
    auto count_angle = [&](long long d)
    {
        return down(r - d, 360) - down(l - d - 1, 360);
    };
    long long ans = count_angle(t);
    if (t > 0 && t < 180)
        ans += count_angle(-t);
    cout << ans << "\n";
}
