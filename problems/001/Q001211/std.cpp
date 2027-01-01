#include <bits/stdc++.h>
using namespace std;
bool valid(long long x)
{
    return -2147483648LL <= x && x <= 2147483647LL;
}
int main()
{
    long long a, b, c;
    cin >> a >> b >> c;
    long long p = a * b;
    if (!valid(p))
        cout << "MUL";
    else if (!valid(p + c))
        cout << "ADD";
    else
        cout << p + c;
}
