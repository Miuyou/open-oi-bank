#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int n, l[N], r[N], a[N], rt, tot;
void add(int &x, int v)
{
    if (!x)
    {
        x = ++tot;
        a[x] = v;
        return;
    }
    if (v < a[x])
        add(l[x], v);
    else
        add(r[x], v);
}
void print(int x)
{
    if (!x)
        return;
    printf("%d ", a[x]);
    print(l[x]);
    print(r[x]);
}

void del(int &x, int v)
{
    if (a[x] > v)
        del(l[x], v);
    else if (a[x] < v)
        del(r[x], v);
    else if (!l[x] || !r[x])
        x = l[x] + r[x];
    else
    {
        int y = r[x];
        while (l[y])
            y = l[y];
        a[x] = a[y];
        del(r[x], a[y]);
    }
}
int main()
{
    int k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        add(rt, x);
    }
    while (k--)
    {
        int x;
        cin >> x;
        del(rt, x);
    }
    print(rt);
}
