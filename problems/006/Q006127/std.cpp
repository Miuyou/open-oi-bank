#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int main()
{
    long long n, m, a, b, ans = 0;
    cin >> n >> m >> a >> b;
    while (true)
    {
        ans = (ans + n * (n - 1) / 2 % mod * (a / m) + n * (b / m)) % mod;
        a %= m;
        b %= m;
        long long t = a * n + b;
        if (t < m)
            break;
        n = t / m;
        b = t % m;
        swap(a, m);
    }
    cout << ans;
}
