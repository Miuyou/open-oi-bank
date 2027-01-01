#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const int mod = 1000000007;
long long p[N], q[N];
int main()
{
    int n, l, r, b = 0;
    string s;
    cin >> n >> l >> r >> s;
    p[0] = 1;
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        b += s[i - 1] == '1';
        f = 0;
        if (i >= l)
        {
            long long x = p[i - l], y = q[i - l];
            if (i > r)
            {
                x = (x - p[i - r - 1] + mod) % mod;
                y = (y - q[i - r - 1] + mod) % mod;
            }
            f = (b * x - y + mod) % mod;
        }
        p[i] = (p[i - 1] + f) % mod;
        q[i] = (q[i - 1] + b * f) % mod;
    }
    cout << f;
}
