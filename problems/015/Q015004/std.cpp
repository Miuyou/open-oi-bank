#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, a[N], b[N];
int main()
{
    cin >> n >> q;
    while (q--)
    {
        char op;
        int d;
        cin >> op;
        if (op == '?')
        {
            int x, y;
            cin >> x >> y;
            d = min({x, y, n + 1 - x, n + 1 - y});
            for (int i = 1; i <= a[d]; ++i)
            {
                int t = x;
                x = n + 1 - y;
                y = t;
            }
            if (b[d])
                swap(x, y);
            cout << 1LL * (x - 1) * n + y << "\n";
        }
        else
        {
            cin >> d;
            if (op == 'R')
                a[d] = (a[d] + 1) % 4;
            else
            {
                b[d] ^= 1;
                a[d] = (4 - a[d]) % 4;
            }
        }
    }
}
