#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    auto a = 0LL;
    auto b = 0.0;
    while (n--)
    {
        int d;
        cin >> d;
        a += d / 2.0;
        b += d / 2.0;
    }
    cout << 2 * a << ' ' << (long long)(2 * b);
}
