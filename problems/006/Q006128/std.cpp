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
int main()
{
    long long n, m, a, b, l, r;
    cin >> n >> m >> a >> b >> l >> r;
    cout << sum(n, a, b + m - l, m) - sum(n, a, b + m - r - 1, m);
}
