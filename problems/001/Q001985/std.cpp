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
int to[N], cnt[N];
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    for (int i = n; i >= 2; --i)
    {
        int j = i + i / lp[i];
        if (j > n)
            to[i] = i;
        else
        {
            to[i] = to[j];
            cnt[i] = cnt[j] + 1;
        }
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        printf("%d %d\n", to[x], cnt[x]);
    }
}
