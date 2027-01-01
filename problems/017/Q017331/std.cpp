#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long c[2] = {0, 1}, f[2];
int main()
{
    string s;
    cin >> s;
    long long p = 1;
    for (char ch : s)
    {
        long long a[2] = {}, b[2] = {};
        for (int t = 0; t <= 1; ++t)
        {
            int h = t ? ch - '0' : 1;
            for (int d = 0; d <= h; ++d)
            {
                int u = t && d == h;
                a[u] = (a[u] + c[t]) % mod;
                b[u] = (b[u] + 3 * f[t] + p * d * c[t]) % mod;
            }
        }
        copy(a, a + 2, c);
        copy(b, b + 2, f);
        p = p * 2 % mod;
    }
    cout << (f[0] + f[1]) % mod;
}
