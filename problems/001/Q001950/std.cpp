#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], cnt[N];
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
    int n, m, top = 0;
    cin >> n >> m;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        top = max(top, x);
        for (int d = 2; d <= x / d; ++d)
        {
            int t = 1;
            while (x % d == 0)
            {
                x /= d;
                t *= d;
                p[t] = d;
                ++cnt[t];
            }
        }
        if (x > 1)
        {
            p[x] = x;
            ++cnt[x];
        }
    }
    long long ans = 1 % m;
    for (int i = 2; i <= top; ++i)
    {
        if (cnt[i] < 2)
            continue;
        long long k = 1LL * cnt[i] * (cnt[i] - 1) / 2;
        ans = ans * power(p[i], k, m) % m;
    }
    cout << ans;
}
