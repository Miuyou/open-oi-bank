#include <bits/stdc++.h>
using namespace std;
int shift(int v, int d, int len)
{
    v += d;
    if (v > len)
        v = len;
    if (v < 0)
        v = 0;
    return v;
}
int main()
{
    int n, len, x;
    cin >> n >> len >> x;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        int d;
        cin >> c >> d;
        int y = shift(x, d, len);
        cout << y << '\n';
        if (c == 'C')
            x = y;
    }
    cout << x;
}
