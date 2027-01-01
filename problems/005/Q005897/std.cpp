#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, k = 1;
    cin >> n >> m;
    int a = 0, b = 0;
    while (n % 2 == 0)
    {
        n /= 2;
        ++a;
    }
    while (n % 5 == 0)
    {
        n /= 5;
        ++b;
    }
    while (a < b && k * 2 <= m)
    {
        k *= 2;
        ++a;
    }
    while (a > b && k * 5 <= m)
    {
        k *= 5;
        ++b;
    }
    while (k * 10 <= m)
    {
        k *= 10;
        ++a;
        ++b;
    }
    cout << m / k * k << " " << min(a, b);
}
