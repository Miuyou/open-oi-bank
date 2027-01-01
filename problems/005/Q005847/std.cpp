#include <bits/stdc++.h>
using namespace std;
int a[1010], b[1010], ans, cnt;
void work(int x, int y)
{
    if (!x || !y)
        return;
    if (x + y > ans)
    {
        ans = x + y;
        cnt = 0;
    }
    if (x + y == ans)
        ++cnt;
}
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        b[x] = a[x];
        a[x] = i;
        m = max(m, x);
    }
    work(a[1], b[1]);
    for (int i = 1; i <= m; ++i)
    {
        for (int j = i + 1; j <= m; ++j)
        {
            if (gcd(i, j) == 1)
                work(a[i], a[j]);
        }
    }
    if (!ans)
        puts("-1");
    else
        cout << ans << " " << cnt;
}
