#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int n;
    string c, d;
    cin >> n >> c >> d;
    long long a = 0, b = 0, f = 0;
    for (int i = 0; i < n; ++i)
    {
        long long u = a, v = b, g = f;
        if (d[i] == '1')
        {
            swap(u, v);
            g = (a * b - f + mod) % mod;
        }
        f = (f + g + a * v + (c[i] == 'A' ? v : a)) % mod;
        a = (a + u + (c[i] == 'A')) % mod;
        b = (b + v + (c[i] == 'B')) % mod;
    }
    cout << f;
}
