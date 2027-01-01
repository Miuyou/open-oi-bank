#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int l[N], r[N], a[N];
int main()
{
    int n, q, top = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        l[i] = i - 1;
        r[i] = i + 1;
    }
    while (q--)
    {
        char c;
        int x;
        cin >> c;
        if (c == 'R')
        {
            if (!top)
                continue;
            x = a[top--];
            r[l[x]] = x;
            l[r[x]] = x;
        }
        else
        {
            cin >> x;
            if (c == 'D')
            {
                a[++top] = x;
                r[l[x]] = r[x];
                l[r[x]] = l[x];
            }
            else
                cout << l[x] << " " << (r[x] <= n ? r[x] : 0) << "\n";
        }
    }
}
