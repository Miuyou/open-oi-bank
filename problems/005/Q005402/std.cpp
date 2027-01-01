#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int p[N], a[N], l[N], r[N], tot;
bool ok = 1;
int build(int x, int y)
{
    if (x > y || !ok)
        return 0;
    int z = a[++tot], k = p[z];
    if (k < x || k > y)
    {
        ok = 0;
        return 0;
    }
    l[z] = build(x, k - 1);
    r[z] = build(k + 1, y);
    return z;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x] = i;
    }
    build(1, n);
    if (!ok)
    {
        puts("-1");
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d %d\n", l[i], r[i]);
}
