#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Point
{
    long long x, y;
} a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].x >> a[i].y;
    Point *p = a + 1, *q = a + n;
    while (m--)
    {
        string op;
        cin >> op;
        if (op == "P" || op == "Q")
        {
            int i;
            cin >> i;
            if (op == "P")
                p = a + i;
            else
                q = a + i;
        }
        else if (op == "p=q")
            p = q;
        else if (op == "*p=*q")
            *p = *q;
        else
        {
            string e;
            int d;
            cin >> e >> d;
            char name = e[0] == '(' ? e[2] : e[0];
            Point *t = name == 'p' ? p : q;
            cout << "a[" << t - a << "]." << e.back() << " ";
            if (e.back() == 'x')
            {
                t->x += d;
                cout << t->x << "\n";
            }
            else
            {
                (*t).y += d;
                cout << (*t).y << "\n";
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i].x << " " << a[i].y << "\n";
}
