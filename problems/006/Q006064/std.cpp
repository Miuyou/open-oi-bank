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
    long long n, d, x, y;
    int q;
    cin >> n >> d >> q;
    long long g = exgcd(d, n, x, y), m = n / g;
    x = (x % m + m) % m;
    while (q--)
    {
        long long p;
        cin >> p;
        cout << p % g * m + p / g * x % m + 1 << '\n';
    }
}
