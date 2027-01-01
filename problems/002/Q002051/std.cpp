#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], p[N];
bool cmp(int x, int y)
{
    if (a[x] != a[y])
        return a[x] > a[y];
    return x < y;
}
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        sum += a[i];
        p[i] = i;
    }
    if (sum % m)
    {
        puts("-1");
        return 0;
    }
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= sum / m; ++i)
        a[p[i]] -= m;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += abs(a[i]);
    printf("%lld\n", ans);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
