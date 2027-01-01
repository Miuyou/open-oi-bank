#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, l, r;
    cin >> n >> l >> r;
    r = min(r, n);
    long long ans = 0;
    while (l <= r)
    {
        long long v = n / l, h = min(r, n / v);
        ans += (h - l + 1) * v;
        l = h + 1;
    }
    cout << ans << '\n';
}
