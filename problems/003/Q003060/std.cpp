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
        int t;
        scanf("%d", &t);
        if (!t || p == 2)
        {
            puts("0");
            continue;
        }
        int c = p - power(t, p - 2, p);
        int same = power(c, (p - 1) / 2, p) == 1 ? 2 : 0;
        printf("%d\n", (p - 1 - same) / 2);
    }
}
