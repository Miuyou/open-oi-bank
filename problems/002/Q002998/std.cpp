#include <bits/stdc++.h>
using namespace std;
int p[12], tot;
void split(int n)
{
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        p[++tot] = i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        p[++tot] = n;
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    split(n);
    while (q--)
    {
        int a, b, ans = n;
        scanf("%d%d", &a, &b);
        for (int i = 1; i <= tot; ++i)
        {
            if (a % p[i])
                ans -= ans / p[i];
            else if (b % p[i] == 0)
            {
                ans = 0;
                break;
            }
        }
        printf("%d\n", ans);
    }
}
