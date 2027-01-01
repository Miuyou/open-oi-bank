#include <bits/stdc++.h>
using namespace std;
int a[200005], b[200005], last[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        a[i] = -1;
    int t = 0;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        cin >> op;
        if (op == 'E')
        {
            t = i;
            continue;
        }
        int x;
        cin >> x;
        if (op == 'N')
        {
            int v;
            cin >> v;
            if (a[x] == -1)
                a[x] = v;
        }
        if (op == 'D' && a[x] != -1)
        {
            b[x] = a[x];
            a[x] = -1;
            last[x] = i;
        }
        if (op == 'U' && last[x] > t && a[x] == -1)
        {
            a[x] = b[x];
            last[x] = 0;
        }
    }
    int ca = 0, cb = 0;
    long long sa = 0, sb = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] != -1)
        {
            ++ca;
            sa += a[i];
        }
        if (last[i] > t)
        {
            ++cb;
            sb += b[i];
        }
    }
    cout << ca << ' ' << sa << ' ' << cb << ' ' << sb;
}
