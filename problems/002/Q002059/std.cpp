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
    int q;
    scanf("%d", &q);
    while (q--)
    {
        long long a, k;
        int m;
        scanf("%lld%lld%d", &a, &k, &m);
        printf("%d\n", power((a % m + m) % m, k, m));
    }
}
