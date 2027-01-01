#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, y, ans = 0;
    cin >> x >> y;
    while (y)
    {
        ans += x / y;
        x %= y;
        swap(x, y);
    }
    cout << (x == 1 ? ans - 1 : -1);
}
