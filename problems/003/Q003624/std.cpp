#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], bit[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] += d;
}
int query(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[i];
    return s;
}
int main()
{
    int w, s = 0;
    cin >> n >> w;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        a[i] = (x + s) % n + 1;
        if (i > w)
            add(a[i - w], -1);
        add(a[i], 1);
        s = min(i, w) - query(a[i] - 1);
        printf("%d\n", s);
    }
}
