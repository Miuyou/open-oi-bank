#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        char op;
        long long m, x;
        cin >> op >> m >> x;
        long long size = 1LL << __builtin_popcountll(m);
        if ((op == 'K' && (x < 1 || x > size)) || (op == 'R' && (m & x) != x))
        {
            cout << "-1\n";
            continue;
        }
        long long y = 0;
        if (op == 'K')
            x = size - x;
        int k = 0;
        for (int i = 0; i < 60; ++i)
            if (m >> i & 1)
            {
                if (op == 'K')
                    y |= (x >> k & 1) << i;
                else
                    y |= (x >> i & 1) << k;
                ++k;
            }
        cout << (op == 'K' ? y : size - y) << "\n";
    }
}
