#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    int g = m, x;
    long long w = 1;
    for (int i = 1; i < n; ++i)
    {
        cin >> x;
        g = gcd(g, x);
        w = w * m % 998244353;
    }
    cin >> x;
    int d = gcd(g, x);
    if (t % d)
        cout << "0 0";
    else
        cout << w * d % 998244353 << ' ' << m / g * d;
}
