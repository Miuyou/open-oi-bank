#include <bits/stdc++.h>
using namespace std;
long long f[1 << 18];
int main()
{
    int m;
    cin >> m;
    int n = 1 << m;
    for (int i = 0; i < n; ++i)
        cin >> f[i];
    for (int j = 0; j < m; ++j)
    {
        for (int i = 0; i < n; ++i)
        {
            if (i >> j & 1)
                f[i] -= f[i ^ (1 << j)];
        }
    }
    for (int i = 0; i < n; ++i)
    {
        if (f[i] < 0)
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 0; i < n; ++i)
    {
        if (i)
            cout << " ";
        cout << f[i];
    }
}
