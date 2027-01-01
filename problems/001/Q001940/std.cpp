#include <bits/stdc++.h>
using namespace std;
int countFactors(long long x)
{
    int ans = 0;
    for (long long p = 2; p <= x / p; ++p)
    {
        while (x % p == 0)
        {
            ++ans;
            x /= p;
        }
    }
    return ans + (x > 1);
}
int main()
{
    long long x, y;
    cin >> x >> y;
    long long g = gcd(x, y);
    int u = countFactors(x / g), v = countFactors(y / g);
    cout << (u == v ? u : -1);
}
