#include <bits/stdc++.h>
using namespace std;
class Store
{
    int c, s, r = 0;

public:
    void read()
    {
        cin >> c >> s;
    }
    int freeGoods() const
    {
        return s - r;
    }
    int space() const
    {
        return c - s;
    }
    int book(int d)
    {
        d = min(d, freeGoods());
        r += d;
        return d;
    }
    int release(int d)
    {
        d = min(d, r);
        r -= d;
        return d;
    }
    int take(int d)
    {
        d = release(d);
        s -= d;
        return d;
    }
    int transfer(Store &b, int d, int e)
    {
        int x = min(d, freeGoods()), y = min(e, b.freeGoods());
        int u = min(x, b.space() + y), v = min(y, space() + x);
        s += v - u;
        b.s += u - v;
        return u + v;
    }
} a[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        a[i].read();
    while (m--)
    {
        char op;
        int x, y, d, e, t;
        cin >> op >> x;
        if (op == 'M')
        {
            cin >> y >> d >> e;
            t = a[x].transfer(a[y], d, e);
        }
        else
        {
            cin >> d;
            if (op == 'B')
                t = a[x].book(d);
            else if (op == 'R')
                t = a[x].release(d);
            else
                t = a[x].take(d);
        }
        cout << t << " " << a[x].freeGoods() << " " << a[x].space() << "\n";
    }
}
