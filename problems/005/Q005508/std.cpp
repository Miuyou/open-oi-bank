#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b;
    cin >> n >> a >> b;
    long long m = n * (n - 1) / 2;
    if (a > 1 && b > 1)
        cout << -1;
    else if (a > 1)
        cout << n - a << " " << (n - a) * (n - a + 1) / 2;
    else if (b > 1)
        cout << m - (n - b) * (n - b + 1) / 2 << " " << m - (n - b);
    else if (n == 2 || n == 3)
        cout << -1;
    else
        cout << n - 1 << " " << m - n + 1;
}
