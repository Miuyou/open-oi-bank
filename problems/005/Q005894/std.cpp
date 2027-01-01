#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, x = 1;
    int k;
    cin >> n >> k;
    while (k--)
        x *= 10;
    cout << x / gcd(n, x);
}
