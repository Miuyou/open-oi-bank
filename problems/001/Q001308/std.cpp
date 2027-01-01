#include <bits/stdc++.h>
using namespace std;
int l[10], m[10], x[10];

int main()
{
    int d, q;
    cin >> d >> q;
    for (int j = 1; j <= d; ++j)
        cin >> l[j] >> m[j];
    while (q--)
    {
        char op;
        cin >> op;
        long long p = 0;
        if (op == 'A')
        {
            for (int j = 1; j <= d; ++j)
            {
                cin >> x[j];
                p = p * m[j] + (x[j] - l[j]);
            }
            cout << p + 1 << '\n';
        }
        else
        {
            cin >> p;
            --p;
            for (int j = d; j >= 1; --j)
            {
                x[j] = l[j] + p % m[j];
                p /= m[j];
            }
            for (int j = 1; j <= d; ++j)
                cout << x[j] << ' ';
            cout << '\n';
        }
    }
}
