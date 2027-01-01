#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long w, h, b, m;
    cin >> w >> h >> b >> m;
    long long x = (w * b + 31) / 32 * 4, y = (w * 3 + 7) / 8 * 8;
    for (long long k = h; k >= h - 1 && k > 0; --k)
    {
        long long need = 4096 + x * h + y * k;
        if (need <= m)
        {
            cout << k << " " << need;
            return 0;
        }
    }
    long long left = m - 4096 - 2 * x;
    if (h <= 2 || left < x + y)
    {
        cout << "0 0";
        return 0;
    }
    long long k = min(h - 2, left / (x + y));
    cout << k << " " << 4096 + x * (k + 2) + y * k;
}
