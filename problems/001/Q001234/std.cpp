#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], vis[N];
int main()
{
    int q, n = 0, m = 1, last = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        cin >> op;
        if (op == 'A')
        {
            if (n == m)
            {
                m *= 2;
                last = i;
            }
            a[++n] = i;
            vis[i] = 1;
        }
        else if (op == 'D')
        {
            vis[a[n]] = 0;
            n--;
        }
        else
        {
            int x;
            cin >> x;
            cout << (vis[x] && x >= last) << "\n";
        }
    }
}
