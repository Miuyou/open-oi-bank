#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    while (q--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        int cnt = 0;
        while (a != b)
        {
            if (a > b)
                a /= lp[a];
            else
                b /= lp[b];
            ++cnt;
        }
        printf("%d %d\n", cnt, a);
    }
}
