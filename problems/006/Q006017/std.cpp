#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long long a, b = 0;
    cin >> a;
    for (int i = 2; i <= n; ++i)
    {
        long long x;
        cin >> x;
        b |= x ^ a;
    }
    long long d = b & -b;
    cout << 2 * d << " " << a % d << " " << a % d + d;
}
