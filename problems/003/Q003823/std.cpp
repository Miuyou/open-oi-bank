#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    cin >> n >> m;
    long long ans = 0;
    for (long long l = 1, h; l <= m; l = h + 1)
    {
        long long v = n / l;
        h = v ? min(m, n / v) : m;
        long long c = h - l + 1;
        ans += c * (c - 1) / 2;
    }
    cout << ans << '\n';
}
