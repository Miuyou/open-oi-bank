#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, r;
    long long k;
    cin >> n >> k >> r;
    int m = n - r + 1;
    int f = (k - 1) % m;
    for (int i = m + 1; i <= n; ++i)
    {
        int p = (k - 1) % i;
        f = (p - 1 - f + i) % i;
    }
    cout << f + 1;
}
