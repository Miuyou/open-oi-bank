#include <bits/stdc++.h>
using namespace std;
int a[5010], st[5010];
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int op, x;
        cin >> op >> x;
        int j = x % n, u = -1, p = -1, cnt = 0;
        while (cnt < n)
        {
            ++cnt;
            if (st[j] == 1 && a[j] == x)
            {
                p = j;
                break;
            }
            if (st[j] != 1 && u < 0)
                u = j;
            if (!st[j])
                break;
            if (++j == n)
                j = 0;
        }
        if (op == 1 && p < 0 && u >= 0)
        {
            p = u;
            a[u] = x;
            st[u] = 1;
        }
        if (op == 2 && p >= 0)
            st[p] = 2;
        cout << p << " " << cnt << "\n";
    }
}
