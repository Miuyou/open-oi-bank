#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], pos[N], tot;
int main()
{
    int n, q;
    cin >> n >> q;
    int cnt = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
        {
            int x = i * p[j];
            lp[x] = p[j];
            pos[x] = ++cnt;
        }
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        if (!pos[x])
            puts("0 0 0");
        else
            printf("%d %d %d\n", pos[x], x / lp[x], lp[x]);
    }
}
