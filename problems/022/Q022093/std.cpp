#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long p[N];
int main()
{
    int n;
    cin >> n;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = p[i - 1] * 2 % mod;
    long long a = 0, b = 0, c = 0, ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        long long x;
        cin >> x;
        long long y = x * x % mod;
        long long t = (y * a % mod - 2 * x * b % mod + c) % mod;
        ans = (ans + t * p[n - j]) % mod;
        a = (a + p[j - 1]) % mod;
        b = (b + p[j - 1] * x) % mod;
        c = (c + p[j - 1] * y) % mod;
    }
    cout << (ans + mod) % mod;
}
