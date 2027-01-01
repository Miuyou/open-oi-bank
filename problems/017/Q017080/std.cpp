#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, pos = 0;
    cin >> n >> m;
    long long first = 0, second = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x = LLONG_MIN, y = LLONG_MIN;
        int p = 0;
        for (int j = 1; j <= m; ++j)
        {
            int a, b;
            cin >> a >> b;
            long long v = a + (b == pos ? second : first);
            if (v > x)
            {
                y = x;
                x = v;
                p = j;
            }
            else
                y = max(y, v);
        }
        first = x;
        second = y;
        pos = p;
    }
    cout << first;
}
