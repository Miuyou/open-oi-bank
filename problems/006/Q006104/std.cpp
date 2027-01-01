#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m, t;
    cin >> m >> t;
    if (gcd(m, t) != 1)
    {
        cout << -1;
        return 0;
    }
    int n = 0;
    long long z = 1;
    for (int i = 1; i < m; ++i)
        if (gcd(i, m) == 1)
        {
            z = z * i % m;
            ++n;
        }
    cout << n - (z != t);
}
