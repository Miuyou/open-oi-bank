#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Seg
{
    int l, r;
};
Seg a[N], b[N];
bool byend(Seg x, Seg y)
{
    return x.r < y.r;
}
bool bystart(Seg x, Seg y)
{
    return x.l < y.l;
}
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        scanf("%d%d%d", &a[i].l, &a[i].r, &c);
        if (c)
            b[++m] = a[i];
    }
    sort(a + 1, a + n + 1, byend);
    sort(b + 1, b + m + 1, bystart);
    int reach = INT_MIN, far = INT_MIN, j = 1, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i].l <= reach)
            continue;
        while (j <= m && b[j].l <= a[i].r)
        {
            far = max(far, b[j].r);
            ++j;
        }
        if (far < a[i].l)
        {
            cout << -1;
            return 0;
        }
        reach = far;
        ++ans;
    }
    cout << ans;
}
