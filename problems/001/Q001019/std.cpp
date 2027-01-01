#include <bits/stdc++.h>
using namespace std;
int last[200005], rev[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    int l = 1, r = 0, p = 1, t = 0;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'C')
        {
            if (last[x] < t)
                rev[x] = 0;
            rev[x] ^= 1;
            last[x] = i;
        }
        else
        {
            t = i;
            l = r = x;
            if (op == 'S')
            {
                l = min(x, p);
                r = max(x, p);
            }
        }
        if (op != 'S')
            p = x;
    }
    for (int i = 1; i <= n; ++i)
    {
        int v = l <= i && i <= r;
        if (last[i] > t)
            v ^= rev[i];
        cout << v;
    }
}
