#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a = 0, b = 0, c = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        float f = x;
        double d = x;
        if ((long long)f == x)
            ++a;
        else if ((long long)d == x)
            ++b;
        else
            ++c;
    }
    cout << a << ' ' << b << ' ' << c;
}
