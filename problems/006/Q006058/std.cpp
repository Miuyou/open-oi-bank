#include <bits/stdc++.h>
using namespace std;
long long exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
int c[1000010];
int main()
{
    int n, m;
    cin >> n >> m;
    long long ans = 0;
    for (int i = 1, a; i <= n; ++i)
    {
        cin >> a;
        a %= m;
        long long x, y;
        if (exgcd(a, m, x, y) != 1)
            continue;
        ans += c[(x % m + m) % m];
        ++c[a];
    }
    cout << ans;
}
