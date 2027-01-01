#include <bits/stdc++.h>
using namespace std;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    long long n;
    int c, m;
    cin >> n >> c >> m;
    long long ans = 0;
    for (long long l = 1, h; l <= n; l = h + 1)
    {
        long long v = n / l;
        h = n / v;
        ans = (ans + (h - l + 1) % m * power(c, v, m)) % m;
    }
    cout << ans << '\n';
}
