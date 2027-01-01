#include <bits/stdc++.h>
using namespace std;
const int N = 100 + 10;
int f[N];
int main()
{
    int m, t, ans = 0;
    cin >> m >> t;
    for (int x = 1; x < m; ++x)
    {
        if (gcd(x, m) != 1)
            continue;
        int a = 1;
        do
        {
            a = a * x % m;
            ++f[x];
        } while (a != 1);
        for (int y = 1; y < x; ++y)
        {
            if (f[y] && lcm(f[x], f[y]) == t)
                ++ans;
        }
    }
    cout << ans;
}
