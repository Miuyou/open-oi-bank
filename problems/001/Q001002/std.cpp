#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, d, c, b;
    cin >> a >> d >> c >> b;
    long long n = a * 1024 * 1024 - d, k = b * 1024 + c;
    cout << n / k << ' ' << n % k;
}
