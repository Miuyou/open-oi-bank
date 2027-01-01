#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, x = 1;
    int d;
    cin >> l >> r >> d;
    for (int i = 0; 9 * i - 1 < d; ++i)
    {
        if (x > (r + 1) / 10)
        {
            cout << 0;
            return 0;
        }
        x *= 10;
    }
    cout << (r + 1) / x - l / x;
}
