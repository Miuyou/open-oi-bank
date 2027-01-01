#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
int main()
{
    int n;
    cin >> n;
    long long c = 1, x = 0, y = 0, p = 0, q = 0, h = 0;
    while (n--)
    {
        long long a, b;
        cin >> a >> b;
        long long r = (p + q + 2 * h) % mod, s = (x + y) % mod;
        long long np = (p + r + 2 * a * s + a * a % mod * c) % mod;
        long long nq = (q + r + 2 * b * s + b * b % mod * c) % mod;
        long long nh = (r + a * y + b * x) % mod;
        long long nx = (2 * x + y + a * c) % mod;
        long long ny = (x + 2 * y + b * c) % mod;
        p = np;
        q = nq;
        h = nh;
        x = nx;
        y = ny;
        c = 2 * c % mod;
    }
    cout << (p + q - 2 * h + 2 * mod) % mod;
}
