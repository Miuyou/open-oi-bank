#include <bits/stdc++.h>
using namespace std;
long long low(long long n, long long p)
{
    return (max(0LL, (2 * p - 1) * n) + 199) / 200;
}
long long high(long long n, long long p)
{
    return min(n, ((2 * p + 1) * n - 1) / 200);
}
int main()
{
    long long n, m, p, q;
    cin >> n >> m >> p >> q;
    long long a = low(n, p), b = high(n, p);
    long long c = low(n + m, q), d = high(n + m, q);
    long long l = max(0LL, c - b), r = min(m, d - a);
    if (a > b || c > d || l > r)
        cout << "NONE";
    else
        cout << l << ' ' << r;
}
