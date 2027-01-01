#include <bits/stdc++.h>
using namespace std;
const int N = 5000000 + 10;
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
int s[N], p[N];
int main()
{
    int n, q;
    cin >> n >> q;
    sieve(n);
    int tot = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!bad[i])
            p[++tot] = i;
        s[i] = tot;
    }
    while (q--)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        int cnt = s[r] - s[l - 1];
        printf("%d %d\n", cnt, cnt < k ? -1 : p[s[l - 1] + k]);
    }
}
