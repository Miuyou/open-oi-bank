#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, k, p[N], a[N], c[N];
void add(int x, int v)
{
    for (int i = x; i <= n; i += i & -i)
        c[i] += v;
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    int m, q;
    cin >> n >> m >> k >> q;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d", &p[i]);
        a[p[i]]++;
    }
    for (int i = 1; i <= n; ++i)
        if (a[i] >= k)
            add(i, 1);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            int t = p[x];
            if (t == y)
                continue;
            if (a[t] == k)
                add(t, -1);
            a[t]--;
            a[y]++;
            if (a[y] == k)
                add(y, 1);
            p[x] = y;
        }
        else
            printf("%d\n", sum(y) - sum(x - 1));
    }
}
