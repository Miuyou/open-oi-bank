#include <bits/stdc++.h>
using namespace std;
long long sum(long long n, long long a, long long b, long long m)
{
    long long ans = 0;
    while (n)
    {
        ans += n * (n - 1) / 2 * (a / m) + n * (b / m);
        a %= m;
        b %= m;
        long long x = a * n + b;
        if (x < m)
            break;
        n = x / m;
        b = x % m;
        swap(a, m);
    }
    return ans;
}
long long m, a, b;
bool check(long long n, long long x)
{
    return n + sum(n, a, b, m) > sum(n, a, b + m - 1 - x, m);
}
int main()
{
    long long n;
    cin >> n >> m >> a >> b;
    long long l = 0, r = m - 1;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(n, mid))
            r = mid;
        else
            l = mid + 1;
    }
    long long ans = l;
    l = 1;
    r = n;
    while (l < r)
    {
        long long mid = (l + r) / 2;
        if (check(mid, ans))
            r = mid;
        else
            l = mid + 1;
    }
    cout << ans << " " << l - 1;
}
