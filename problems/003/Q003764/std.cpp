#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[N * 4][13], a[13][2], m;
string s;
void pushup(int x)
{
    for (int i = 1; i <= m; ++i)
        f[x][i] = f[x * 2 + 1][f[x * 2][i]];
}
void build(int x, int l, int r)
{
    if (l == r)
    {
        for (int i = 1; i <= m; ++i)
            f[x][i] = a[i][s[l - 1] - '0'];
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    pushup(x);
}
void change(int x, int l, int r, int p, int c)
{
    if (l == r)
    {
        for (int i = 1; i <= m; ++i)
            f[x][i] = a[i][c];
        return;
    }
    int mid = (l + r) / 2;
    if (p <= mid)
        change(x * 2, l, mid, p, c);
    else
        change(x * 2 + 1, mid + 1, r, p, c);
    pushup(x);
}
int main()
{
    int n, q;
    cin >> m >> n >> q;
    for (int i = 1; i <= m; ++i)
        cin >> a[i][0] >> a[i][1];
    cin >> s;
    build(1, 1, n);
    while (q--)
    {
        int x, c, p;
        scanf("%d%d%d", &x, &c, &p);
        change(1, 1, n, x, c);
        printf("%d\n", f[1][p]);
    }
}
