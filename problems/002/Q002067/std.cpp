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
    int c, w, m;
    cin >> n >> c >> w >> m;
    int u = min(n, 1LL * w);
    if (u > c)
    {
        cout << 0;
        return 0;
    }
    long long ans = 1 % m;
    for (int i = 0; i < u; ++i)
        ans = ans * (c - i) % m;
    if (n > w)
        ans = ans * power(c - w + 1, n - w, m) % m;
    cout << ans;
}
