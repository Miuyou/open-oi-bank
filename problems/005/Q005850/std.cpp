#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long b, m;
    cin >> b >> m;
    int t = 0;
    while (m > 1)
    {
        long long d = gcd(b, m);
        if (d == 1)
        {
            puts("-1");
            return 0;
        }
        m /= d;
        t++;
    }
    cout << t;
}
