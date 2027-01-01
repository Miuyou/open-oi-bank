#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int a[N];
int main()
{
    int n, p;
    scanf("%d%d", &n, &p);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        a[i] = (a[i] % p + p) % p;
    }
    sort(a + 1, a + n + 1);
    long long ans = 1LL * n * (n - 1) / 2;
    for (int i = 1, j; i <= n; i = j)
    {
        j = i + 1;
        while (j <= n && a[j] == a[i])
            ++j;
        ans -= 1LL * (j - i) * (j - i - 1) / 2;
    }
    printf("%lld\n", ans);
}
