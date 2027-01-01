#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long a = 1 % m, b = 0, c = 0, d = 0;
    if (!n)
    {
        cout << a << " " << b << "\n";
        return 0;
    }
    for (int i = 2; i <= n; ++i)
    {
        long long e = (b + d) * (i - 1) % m, o = (a + c) * (i - 1) % m;
        a = c;
        b = d;
        c = e;
        d = o;
    }
    cout << c << " " << d << "\n";
}
