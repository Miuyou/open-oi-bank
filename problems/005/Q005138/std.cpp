#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int a[N], st[N];
long long d[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    a[n + 1] = -1;
    for (int i = 1; i <= n + 1; ++i)
    {
        while (top && a[st[top]] >= a[i])
        {
            int p = st[top--], x = p - st[top], y = i - p;
            d[1] += a[p];
            d[x + 1] -= a[p];
            d[y + 1] -= a[p];
            d[x + y + 1] += a[p];
        }
        st[++top] = i;
    }
    long long ans = 0, k = 0;
    for (int i = 1; i <= n; ++i)
    {
        k += d[i];
        ans += k;
        printf("%lld%c", ans, i == n ? '\n' : ' ');
    }
}
