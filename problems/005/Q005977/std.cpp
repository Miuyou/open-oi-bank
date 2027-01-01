#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int p[N], f[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
        {
            f[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= f[i] && i <= n / p[j]; ++j)
            f[i * p[j]] = p[j];
    }
}
int a[N], d[N];
int main()
{
    int n, k;
    cin >> n >> k;
    init(n);
    for (int i = 1; i <= k; ++i)
        cin >> a[i];
    sort(a + 1, a + k + 1, greater<int>());
    for (int i = 2; i <= n; ++i)
    {
        d[i] = d[i / f[i]] + 1;
        if (d[i] >= k)
        {
            puts("-1");
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", a[d[i] + 1]);
}
