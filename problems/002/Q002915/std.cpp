#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int a[N], pre[N], suf[N];
int main()
{
    int n, cnt = 0, ans = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        pre[i] = gcd(pre[i - 1], a[i]);
        cnt += a[i] > 0;
    }
    for (int i = n; i; --i)
        suf[i] = gcd(suf[i + 1], a[i]);
    for (int i = 1; i <= n; ++i)
    {
        int b;
        scanf("%d", &b);
        int k = cnt - (a[i] > 0) + (b > 0);
        int g = gcd(gcd(pre[i - 1], suf[i + 1]), b);
        if (k > 0 && k < n && g == 1)
            ++ans;
    }
    printf("%d\n", ans);
}
