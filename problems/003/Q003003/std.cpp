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
        int h, ans = n;
        scanf("%d", &h);
        for (int i = 1; i <= tot; ++i)
        {
            int c = h % p[i] ? 2 : 1;
            ans = ans / p[i] * (p[i] - c);
        }
        for (int v : {h, h + n})
            if (v % 2 == 0 && gcd(v / 2, n) == 1)
                --ans;
        printf("%d\n", ans / 2);
    }
}
