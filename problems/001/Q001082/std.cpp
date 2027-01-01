#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b;
    cin >> n >> a >> b;
    long long x = a / b * n;
    cout << x << ' ' << a * n / b - x;
}
