#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N];
long long c[N];
void add(int x, int v)
{
    for (int i = x; i <= n; i += i & -i)
        c[i] += v;
}
int get(long long s)
{
    if (s < 0)
        return -1;
    int p = 0;
    for (int k = 18; k >= 0; --k)
    {
        int t = p + (1 << k);
        if (t <= n && c[t] <= s)
        {
            s -= c[t];
            p = t;
        }
    }
    return p;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(i, a[i]);
    }
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            int i, x;
            scanf("%d%d", &i, &x);
            add(i, x - a[i]);
            a[i] = x;
        }
        else
        {
            long long s;
            scanf("%lld", &s);
            printf("%d\n", get(s) - get(s - 1));
        }
    }
}
