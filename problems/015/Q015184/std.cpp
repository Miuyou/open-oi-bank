#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int fa[N];
long long row[N], col[N], ans;
int findroot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findroot(fa[x]);
}
void join(int x, int y)
{
    x = findroot(x);
    y = findroot(y);
    if (x == y)
        return;
    if (row[x] + col[x] < row[y] + col[y])
        swap(x, y);
    ans -= row[x] * col[x] + row[y] * col[y];
    row[x] += row[y];
    col[x] += col[y];
    fa[y] = x;
    ans += row[x] * col[x];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n + m; ++i)
    {
        fa[i] = i;
        if (i <= n)
            row[i] = 1;
        else
            col[i] = 1;
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, y;
        cin >> x >> y;
        join(x, n + y);
        cout << ans - i << "\n";
    }
}
