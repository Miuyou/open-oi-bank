#include <bits/stdc++.h>
using namespace std;
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
int main()
{
    long long a, b, c, d, n;
    cin >> a >> b >> c >> d >> n;
    for (int q = 1; q <= n; ++q)
    {
        long long p = down(a * q, b) + 1;
        if ((__int128)p * d < c * q)
        {
            cout << p << " " << q << "\n";
            return 0;
        }
    }
    cout << "NONE\n";
}
