#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int h[N], a[N], last[N], sum[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        while (top && a[top] < h[i])
        {
            ans += 1LL * sum[top] * w;
            top--;
        }
        if (top && a[top] == h[i])
        {
            ans += 1LL * sum[top] * w;
            if (top > 1)
                ans += 1LL * last[top - 1] * w;
            sum[top] += w;
            last[top] = w;
        }
        else
        {
            if (top)
                ans += 1LL * last[top] * w;
            a[++top] = h[i];
            sum[top] = last[top] = w;
        }
    }
    cout << ans;
}
