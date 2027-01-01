#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int a, d = 1;
        long long l, r;
        cin >> a >> l >> r;
        for (int p = 2; p <= a / p; ++p)
        {
            if (a % p)
                continue;
            d *= p;
            while (a % p == 0)
                a /= p;
        }
        d *= a;
        cout << r / d - (l - 1) / d << '\n';
    }
}
