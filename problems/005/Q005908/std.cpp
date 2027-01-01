#include <bits/stdc++.h>
using namespace std;
long long a[1010];
int main()
{
    int n;
    cin >> n;
    long long b = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            long long x;
            cin >> x;
            if (i == 1)
                a[j] = x;
            if (i == 2 && j == 3)
                b = x;
        }
    long long t = (__int128)a[2] * a[3] / b;
    long long l = 1, r = 1000000000;
    while (l < r)
    {
        long long m = (l + r) / 2;
        if (m * m >= t)
            r = m;
        else
            l = m + 1;
    }
    cout << l;
    for (int i = 2; i <= n; ++i)
        cout << " " << a[i] / l;
}
