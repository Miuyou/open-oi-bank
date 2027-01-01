#include <bits/stdc++.h>
using namespace std;
int n, a[200010];
long long k;
bool check(int x)
{
    long long cnt = 0;
    for (int i = 1; i <= n; ++i)
        cnt += a[i] / x;
    return cnt >= k;
}
int main()
{
    cin >> n >> k;
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d.%d", &x, &y);
        a[i] = 100 * x + y;
        r = max(r, a[i]);
    }
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    printf("%d.%02d", l / 100, l % 100);
}
