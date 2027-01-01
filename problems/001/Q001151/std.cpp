#include <bits/stdc++.h>
using namespace std;
int main()
{
    int l, r, x, n = 0, cnt = 0;
    cin >> l >> r;
    while (cnt < 2 && cin >> x)
    {
        ++n;
        if (l <= x && x <= r)
            ++cnt;
        else
            cnt = 0;
    }
    cout << (cnt == 2 ? n : -1);
}
