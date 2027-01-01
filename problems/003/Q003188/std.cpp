#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, d, p, q;
    cin >> a >> d >> p >> q;
    long long t = q - p * a * d;
    if (t <= 0)
        cout << "-1\n";
    else
        cout << p * a * a / t + 1 << "\n";
}
