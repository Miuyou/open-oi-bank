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
int main()
{
    int n;
    long long m, d, x, y;
    cin >> n >> m >> d;
    d = (d % m + m) % m;
    long long g = exgcd(d, m, x, y), k = m / g, ans = 0, pre = 0;
    while (n--)
    {
        int v;
        cin >> v;
        if ((v - pre) % g)
        {
            cout << -1;
            return 0;
        }
        long long t = ((v - pre) / g * x % k + k) % k;
        ans += t ? t : k;
        pre = v;
    }
    cout << ans;
}
