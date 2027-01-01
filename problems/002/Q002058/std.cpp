#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, m, a[N], b[N];
bool check(int d)
{
    int v = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (v == m)
            return false;
        if ((v - a[i] + m) % m <= d)
            b[i] = v;
        else if (a[i] > v)
            b[i] = a[i];
        else
            return false;
        v = b[i] + 1;
    }
    return true;
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    if (n > m)
    {
        puts("-1");
        return 0;
    }
    int l = 0, r = m - 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }
    check(l);
    printf("%d\n", l);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", b[i], i == n ? '\n' : ' ');
}
