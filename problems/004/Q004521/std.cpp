#include <bits/stdc++.h>
using namespace std;
long long b[30005];
void add(int l, int r, int v)
{
    b[l] += v;
    b[r + 1] -= v;
}
int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        for (int l = 1, h; l <= n && l <= a; l = h + 1)
        {
            int v = a / l;
            h = min(n, a / v);
            int x = (i - h + n) % n, y = (i - l + n) % n;
            if (x <= y)
                add(x, y, v);
            else
            {
                add(x, n - 1, v);
                add(0, y, v);
            }
        }
    }
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        ans += b[i];
        printf("%lld%c", ans, i + 1 == n ? '\n' : ' ');
    }
}
