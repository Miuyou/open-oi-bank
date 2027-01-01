#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, k;
    cin >> n >> m >> k;
    long long c = (n + m - 1 - k) / m;
    cout << c * (2 * k + 2 + (c - 1) * m) / 2;
}
