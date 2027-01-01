#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, b;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long x = 0;
    for (int j = 0; j < b; ++j)
    {
        long long s = 0;
        for (int i = 1; i <= n; ++i)
            s ^= a[i] + x;
        if (s >> j & 1)
            x += 1LL << j;
    }
    cout << x;
}
