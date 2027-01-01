#include <bits/stdc++.h>
using namespace std;
int val[65][65][65], len[4], axis[4] = {0, 1, 2, 3};

int main()
{
    int q;
    cin >> len[1] >> len[2] >> len[3] >> q;
    for (int i = 1; i <= len[1]; ++i)
    {
        for (int j = 1; j <= len[2]; ++j)
        {
            for (int k = 1; k <= len[3]; ++k)
                cin >> val[i][j][k];
        }
    }
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'S')
        {
            int i, j;
            cin >> i >> j;
            swap(axis[i], axis[j]);
        }
        else if (op == 'F')
        {
            int i;
            cin >> i;
            axis[i] = -axis[i];
        }
        else
        {
            int p[4] = {};
            for (int j = 1; j <= 3; ++j)
            {
                int x, u = abs(axis[j]);
                cin >> x;
                p[u] = axis[j] > 0 ? x : len[u] + 1 - x;
            }
            cout << val[p[1]][p[2]][p[3]] << '\n';
        }
    }
}
