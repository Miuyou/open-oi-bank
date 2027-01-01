#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, g = 0, m = 0;
    long long sum = 0;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        m = max(m, x);
        g = gcd(g, x);
        sum += x;
    }
    long long k = m / g;
    cout << k - n << " " << k * (k + 1) / 2 * g - sum;
}
