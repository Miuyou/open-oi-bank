#include <bits/stdc++.h>
using namespace std;
int main()
{
    string a, b;
    long long l;
    cin >> a >> b >> l;
    long long x = a.size(), y = b.size(), t = lcm(x, y);
    if (a + b != b + a || t > l)
        puts("0 0");
    else
        cout << t << " " << l / t;
}
