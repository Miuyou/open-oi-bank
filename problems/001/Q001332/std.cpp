#include <bits/stdc++.h>
using namespace std;
long long a[200005], *p[200005];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        char c;
        int i;
        cin >> c >> i;
        if (c == 'Q')
        {
            if (p[i])
                cout << *p[i] << '\n';
            else
                cout << "NONE\n";
            continue;
        }
        int x;
        cin >> x;
        if (c == 'P')
            p[i] = &a[x];
        if (c == 'C')
            p[i] = p[x];
        if (c == 'A' && p[i])
            *p[i] += x;
    }
}
