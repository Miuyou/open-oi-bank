#include <bits/stdc++.h>
using namespace std;
int a[200005], d[200005], val[200005];
long long expire[200005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> d[i];
    while (q--)
    {
        char op;
        long long t;
        int x;
        cin >> op >> t >> x;
        if (op == 'U')
            cin >> a[x];
        else
        {
            bool fresh = t >= expire[x];
            if (fresh)
            {
                val[x] = a[x];
                expire[x] = t + d[x];
            }
            cout << val[x] << ' ' << fresh << '\n';
        }
    }
}
