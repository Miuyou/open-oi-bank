#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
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
int s[N], t[N], cnt[N];
int main()
{
    int n, q, p;
    scanf("%d%d%d", &n, &q, &p);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        x = (x % p + p) % p;
        s[i] = (s[i - 1] + x) % p;
        t[i] = (t[i - 1] + (x ? power(x, p - 2, p) : 0)) % p;
        cnt[i] = cnt[i - 1] + (x != 0);
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        long long a = s[r] - s[l - 1], b = t[r] - t[l - 1], c = cnt[r] - cnt[l - 1];
        printf("%lld\n", ((a * b - c * c) % p + p) % p);
    }
}
