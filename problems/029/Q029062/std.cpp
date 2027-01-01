#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int m, b;
        cin >> m >> b;
        long long p = 1, u = 1, r = 1, v = 1;
        for (int i = 0; i < 30; ++i)
        {
            if (!(m >> i & 1))
                continue;
            p *= 3;
            u *= 2;
            if (b >> i & 1)
                r *= 2;
            else
            {
                r *= 3;
                v *= 2;
            }
        }
        long long good = r - u - v + 1;
        cout << p << " " << r - v << " " << p - 2 * u + 1 << " " << good << " " << r - u << " " << good << "\n";
    }
}
