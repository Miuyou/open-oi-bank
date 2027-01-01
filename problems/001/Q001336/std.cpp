#include <bits/stdc++.h>
using namespace std;
int a[200005][4], (*p[200005])[4];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < 4; ++j)
            cin >> a[i][j];
        p[i + 1] = a + i;
    }
    while (q--)
    {
        char t;
        int i, x;
        cin >> t >> i >> x;
        if (t == 'M')
        {
            int r = p[i] - a + x;
            if (r >= 0 && r < n)
                p[i] += x;
        }
        if (t == 'T')
            p[i] = p[x];
        if (t == 'Q')
            cout << p[i] - a + 1 << ' ' << (*p[i])[x - 1] << '\n';
    }
}
