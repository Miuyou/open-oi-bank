#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n;
long long c[N], last[N];
void add(int x, int v)
{
    for (int i = x; i <= n; i += i & -i)
        c[i] += v;
}
long long sum(int x)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    while (q--)
    {
        int op, x, y, v;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d%d", &y, &v);
            add(x, v);
            add(y + 1, -v);
        }
        else
        {
            long long t = sum(x);
            printf("%lld\n", t - last[x]);
            last[x] = t;
        }
    }
}
