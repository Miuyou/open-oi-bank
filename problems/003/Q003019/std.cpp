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
int w[N], s[N];
int main()
{
    int n, q, p;
    scanf("%d%d%d", &n, &q, &p);
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        w[i] = (w[i - 1] + b) % p;
        s[i] = (s[i - 1] + 1LL * a * b) % p;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int x = (w[r] - w[l - 1] + p) % p;
        int y = ((s[r] - s[l - 1]) % p + p) % p;
        if (!x)
        {
            if (y)
                puts("0 -1");
            else
                printf("%d 0\n", p);
        }
        else
            printf("1 %lld\n", 1LL * y * power(x, p - 2, p) % p);
    }
}
