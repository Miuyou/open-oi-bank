#include <bits/stdc++.h>
using namespace std;
long long f[31][31][31][31];

int main()
{
    int a, b, c, d, q;
    cin >> a >> b >> c >> d >> q;
    while (q--)
    {
        char op;
        int x, y, z, w;
        cin >> op >> x >> y >> z >> w;
        if (op == 'Q')
        {
            cout << f[x][y][z][w] << '\n';
            continue;
        }
        int v;
        cin >> v;
        for (int i : {0, x})
        {
            for (int j : {0, y})
            {
                for (int k : {0, z})
                {
                    for (int l : {0, w})
                        f[i][j][k][l] += v;
                }
            }
        }
    }
}
