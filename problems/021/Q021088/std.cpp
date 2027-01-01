#include <bits/stdc++.h>
using namespace std;
const int N = 200010, H = 18;
int p[N], root[N][H], fa[N];
int join(int x, int y)
{
    if (p[x] < p[y] || (p[x] == p[y] && x > y))
        swap(x, y);
    fa[y] = x;
    return x;
}
void combine(int x, int y)
{
    int t = 0;
    for (int i = 0; i < H; ++i)
    {
        int a[3], k = 0;
        if (root[x][i])
            a[k++] = root[x][i];
        if (root[y][i])
            a[k++] = root[y][i];
        if (t)
            a[k++] = t;
        root[x][i] = root[y][i] = t = 0;
        if (k == 3)
        {
            if (a[0] < a[2])
                swap(a[0], a[2]);
            if (a[1] < a[2])
                swap(a[1], a[2]);
        }
        if (k & 1)
            root[y][i] = a[k - 1];
        if (k >= 2)
            t = join(a[0], a[1]);
    }
}
void query(int x, int y)
{
    int a[H], b[H], s = 0, t = 0, z = 0;
    for (; x; x = fa[x])
        a[s++] = x;
    for (; y; y = fa[y])
        b[t++] = y;
    while (s && t && a[s - 1] == b[t - 1])
    {
        z = a[--s];
        --t;
    }
    if (!z)
        cout << "0 -1\n";
    else
        cout << z << " " << s + t << "\n";
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        root[i][0] = i;
    }
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
            combine(x, y);
        else
            query(x, y);
    }
}
