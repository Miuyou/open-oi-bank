#include <bits/stdc++.h>
using namespace std;
bool outside(long long x)
{
    return x < -2147483648LL || x > 2147483647LL;
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        long long a, b, c;
        cin >> a >> b >> c;
        long long d = b - c;
        if (outside(d))
            cout << "SUB\n";
        else if (!d)
            cout << "ZERO\n";
        else if (outside(a / d))
            cout << "DIV\n";
        else
            cout << a / d << '\n';
    }
}
