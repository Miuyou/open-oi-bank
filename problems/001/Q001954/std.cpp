#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int pre[N], nxt[N];
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    for (int i = 1; i <= n; ++i)
        pre[i] = bad[i] ? pre[i - 1] : i;
    for (int i = n; i; --i)
        nxt[i] = bad[i] ? nxt[i + 1] : i;
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int l = pre[x], r = nxt[x];
        if (!l && !r)
            puts("-1");
        else if (!r || (l && x - l <= r - x))
            printf("%d\n", l);
        else
            printf("%d\n", r);
    }
}
