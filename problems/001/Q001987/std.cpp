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
int owner[N], f[30];
bool on[N];
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    int cnt = 0;
    while (q--)
    {
        int t, x;
        scanf("%d%d", &t, &x);
        if (on[x] == (t == 1))
        {
            printf("%d 0\n", cnt);
            continue;
        }
        int k = 0, fail = 0;
        for (int y = x; y > 1;)
        {
            int d = lp[y];
            f[++k] = d;
            if (t == 1 && owner[d] && (!fail || owner[d] < fail))
                fail = owner[d];
            while (y % d == 0)
                y /= d;
        }
        if (!fail)
        {
            on[x] = t == 1;
            cnt += on[x] ? 1 : -1;
            for (int i = 1; i <= k; ++i)
                owner[f[i]] = on[x] ? x : 0;
        }
        printf("%d %d\n", cnt, fail);
    }
}
