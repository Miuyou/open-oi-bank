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
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int a;
        scanf("%d", &a);
        if (!a || p == 2)
            puts("1");
        else
        {
            int v = 4LL * a % p * a % p;
            printf("%d\n", p - power(v, p - 2, p));
        }
    }
}
