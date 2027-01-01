#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, p = 1;
    cin >> n;
    int e = 1;
    do
    {
        int d = n % 10;
        p *= d + 1;
        if (d % 2)
            e = 0;
        n /= 10;
    } while (n);
    cout << (p + e) / 2;
}
