#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int a[N][N], u[N], w[N];
int *r = u, *c = w, rev;
int &cell(int x, int y)
{
    if (rev)
        return a[c[y]][r[x]];
    return a[r[x]][c[y]];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        r[i] = i;
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    }
    for (int j = 1; j <= m; ++j)
        c[j] = j;
    while (q--)
    {
        int op, x, y, v;
        scanf("%d", &op);
        if (op == 3)
        {
            swap(r, c);
            swap(n, m);
            rev ^= 1;
            continue;
        }
        scanf("%d%d", &x, &y);
        if (op == 1)
            swap(r[x], r[y]);
        else if (op == 2)
            swap(c[x], c[y]);
        else
        {
            scanf("%d", &v);
            cell(x, y) = v;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            printf("%d%c", cell(i, j), j == m ? '\n' : ' ');
    }
}
