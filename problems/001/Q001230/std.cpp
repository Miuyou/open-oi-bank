#include <bits/stdc++.h>
using namespace std;
const int N = 6000 + 10;
int a[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        char op;
        int x, y;
        cin >> op >> x;
        if (op == 'I')
        {
            cin >> y;
            int p = n;
            while (p && a[p] != x)
                p--;
            if (!p)
                p = n + 1;
            for (int i = n; i >= p; --i)
                a[i + 1] = a[i];
            a[p] = y;
            n++;
        }
        else
        {
            int p = 1;
            while (p <= n && a[p] != x)
                p++;
            if (p > n)
                continue;
            for (int i = p; i < n; ++i)
                a[i] = a[i + 1];
            n--;
        }
    }
    cout << n << "\n";
    for (int i = 1; i <= n; ++i)
        cout << a[i] << " ";
}
