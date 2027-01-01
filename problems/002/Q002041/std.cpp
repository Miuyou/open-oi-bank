#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int pre[N], pw[N];
char s[N];
int main()
{
    int n, m, q;
    scanf("%d%d%d%s", &n, &m, &q, s + 1);
    pw[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        pre[i] = (10LL * pre[i - 1] + s[i] - '0') % m;
        pw[i] = 10LL * pw[i - 1] % m;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int v = 1LL * pre[l - 1] * pw[r - l + 1] % m;
        printf("%d\n", (pre[r] - v + m) % m);
    }
}
