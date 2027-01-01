#include <bits/stdc++.h>
using namespace std;
const long long M = 4294967296LL;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long x, n;
        cin >> x >> n;
        long long u = x;
        if (u < 0)
            u += M;
        long long v = n == 0 ? M - 1 : n - 1;
        cout << v << ' ' << (u < n) << ' ' << (u <= v) << ' ';
        cout << (x < n) << ' ' << (0 <= x && x < n) << '\n';
    }
}
