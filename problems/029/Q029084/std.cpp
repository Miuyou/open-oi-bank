#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N];
int main()
{
    int n, x;
    long long t;
    cin >> n >> x >> t;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    int ref = x;
    long long b = 0, d = 0, len = 1;
    cout << b << " " << ref << "\n";
    while (d < t && p[x])
    {
        x = p[x];
        ++d;
        if (x == ref)
        {
            long long c = d - b;
            for (long long i = (t - d) % c; i > 0; --i)
                x = p[x];
            cout << d << " " << c << " " << x << "\n";
            return 0;
        }
        if (d - b == len)
        {
            b = d;
            ref = x;
            len *= 2;
            cout << b << " " << ref << "\n";
        }
    }
    cout << d << " 0 " << (d == t ? x : 0) << "\n";
}
