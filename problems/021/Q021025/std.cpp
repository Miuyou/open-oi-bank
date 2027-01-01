#include <bits/stdc++.h>
using namespace std;
const int N = 65;
int x[N];
long long w[N];
int main()
{
    int n, q;
    cin >> n >> q;
    w[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b;
        w[i] = w[i - 1] * b;
    }
    while (q--)
    {
        int op;
        cin >> op;
        long long k = 0;
        if (op == 1)
        {
            cin >> k;
            for (int i = n; i; --i)
            {
                x[i] = k / w[i - 1];
                k %= w[i - 1];
                if (x[i] & 1)
                    k = w[i - 1] - 1 - k;
            }
            for (int i = 1; i <= n; ++i)
                cout << x[i] << (i == n ? '\n' : ' ');
        }
        else
        {
            for (int i = 1; i <= n; ++i)
            {
                cin >> x[i];
                if (x[i] & 1)
                    k = w[i - 1] - 1 - k;
                k += x[i] * w[i - 1];
            }
            cout << k << "\n";
        }
    }
}
