#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a = 0, b = 0;
    long long x = 0, y = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c, t, w;
        cin >> c >> t >> w;
        long long v = (t == a ? y : x) + w;
        cout << v << " ";
        if (c == a)
            x = max(x, v);
        else if (v > y)
        {
            y = v;
            b = c;
            if (y > x)
            {
                swap(x, y);
                swap(a, b);
            }
        }
    }
}
