#include <bits/stdc++.h>
using namespace std;
int val[65][65][65];

int main()
{
    int a, b, c, q;
    cin >> a >> b >> c >> q;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
                cin >> val[i][j][k];
        }
    }
    while (q--)
    {
        int i, j, k, x;
        cin >> i >> j >> k >> x;
        cout << val[i][j][k] << '\n';
        val[i][j][k] = x;
    }
}
