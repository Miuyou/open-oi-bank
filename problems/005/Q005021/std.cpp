#include <bits/stdc++.h>
using namespace std;
int l[300010], r[300010];
void link(int x, int y)
{
    r[x] = y;
    l[y] = x;
}
int main()
{
    int n, q, pre = 0;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        link(pre, x);
        pre = x;
    }
    link(pre, n + 1);
    while (q--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        link(l[x], r[y]);
        link(y, r[z]);
        link(z, x);
    }
    for (int i = r[0]; i <= n; i = r[i])
        printf("%d%c", i, r[i] > n ? '\n' : ' ');
}
