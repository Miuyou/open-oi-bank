#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int rt[N], ls[N], rs[N], dis[N];
long long a[N], tag[N];
void add(int x, long long d)
{
    if (x)
    {
        a[x] += d;
        tag[x] += d;
    }
}
void push(int x)
{
    add(ls[x], tag[x]);
    add(rs[x], tag[x]);
    tag[x] = 0;
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (a[x] > a[y])
        swap(x, y);
    push(x);
    rs[x] = merge(rs[x], y);
    if (dis[ls[x]] < dis[rs[x]])
        swap(ls[x], rs[x]);
    dis[x] = dis[rs[x]] + 1;
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        rt[i] = i;
        dis[i] = 1;
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x;
        if (t == 1)
        {
            cin >> y;
            if (x == y)
                continue;
            rt[x] = merge(rt[x], rt[y]);
            rt[y] = 0;
        }
        else if (t == 2)
        {
            cin >> y;
            add(rt[x], y);
        }
        else
        {
            int p = rt[x];
            if (!p)
                puts("-1");
            else
            {
                cout << a[p] << '\n';
                push(p);
                rt[x] = merge(ls[p], rs[p]);
            }
        }
    }
}
