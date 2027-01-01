#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long s[N];
int h[N], a[N], l[N];
int main()
{
    int n, top = 0, cnt = 0;
    long long ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
    }
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    for (int i = 1; i <= n + 1; ++i)
    {
        int p = i;
        while (top && a[top] > h[i])
        {
            p = l[top];
            long long v = (s[i - 1] - s[p - 1]) * a[top--];
            if (v > ans)
            {
                ans = v;
                cnt = 1;
            }
            else if (v == ans)
                cnt++;
        }
        if (!top || a[top] < h[i])
        {
            a[++top] = h[i];
            l[top] = p;
        }
    }
    cout << ans << " " << cnt;
}
