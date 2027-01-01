#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int p[N], h[N], w[N], a[N], l[N];
long long ans[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &p[i], &h[i], &w[i]);
        while (top && h[a[top]] <= h[i])
            top--;
        l[i] = a[top];
        a[++top] = i;
    }
    top = 0;
    for (int i = n; i >= 1; --i)
    {
        while (top && h[a[top]] <= h[i])
            top--;
        int x = l[i], y = a[top];
        if (y && (!x || p[y] - p[i] < p[i] - p[x]))
            x = y;
        if (x)
            ans[x] += w[i];
        a[++top] = i;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", ans[i]);
}
