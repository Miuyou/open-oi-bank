#include <bits/stdc++.h>
using namespace std;
long long a[200005];

long long byValue(long long x, long long &y, int d)
{
    y += d;
    return x;
}
long long byConst(const long long &x, long long &y, int d)
{
    y += d;
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        char c;
        int i, j, d;
        cin >> c >> i >> j >> d;
        if (c == 'V')
            cout << byValue(a[i], a[j], d) << '\n';
        else
            cout << byConst(a[i], a[j], d) << '\n';
    }
}
