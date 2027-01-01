#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long p, a;
    cin >> p >> a;
    if (!a)
        cout << (p % 4 == 1 ? 2 * p - 1 : 1);
    else
        cout << (p % 4 == 1 ? p - 1 : p + 1);
}
