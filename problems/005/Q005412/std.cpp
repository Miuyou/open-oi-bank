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

int L, R;
int trim(int x)
{
    if (!x)
        return 0;
    if (a[x] < L)
        return trim(r[x]);
    if (a[x] > R)
        return trim(l[x]);
    l[x] = trim(l[x]);
    r[x] = trim(r[x]);
    return x;
}
int main()
{
    cin >> n >> L >> R;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        add(rt, x);
    }
    print(trim(rt));
}
