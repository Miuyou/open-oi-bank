#include <bits/stdc++.h>
using namespace std;
int a[200005], id[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] != -1)
            id[i] = i;
    }
    int tot = n, s = 0, k = 0, v = 0;
    char mode = 'E';
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'W')
        {
            cin >> a[x];
            if (!id[x])
                id[x] = ++tot;
        }
        else if (op == 'D')
        {
            id[x] = 0;
            a[x] = -1;
        }
        else if (op == 'C' || op == 'X')
        {
            mode = id[x] ? op : 'E';
            s = x;
            k = id[x];
            v = a[x];
        }
        else if (!id[x])
        {
            if (mode == 'C')
            {
                id[x] = ++tot;
                a[x] = v;
            }
            else if (mode == 'X' && id[s] == k)
            {
                id[x] = k;
                a[x] = a[s];
                id[s] = 0;
                a[s] = -1;
                mode = 'E';
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
}
