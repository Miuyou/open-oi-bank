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
    string a, b;
    long long m, x, y, r = 0, t = 0;
    cin >> a >> b >> m;
    for (char c : a)
        r = (r * 10 + c - '0') % m;
    for (char c : b)
        t = (t * 10 + c - '0') % m;
    if (exgcd(t, m, x, y) != 1)
        cout << -1;
    else
        cout << r * ((x % m + m) % m) % m;
}
